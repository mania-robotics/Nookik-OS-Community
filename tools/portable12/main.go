// SPDX-License-Identifier: MPL-2.0
package main

import (
	"context"
	"crypto/rand"
	"crypto/sha256"
	"embed"
	"encoding/json"
	"fmt"
	"net"
	"net/http"
	"os"
	"os/exec"
	"path/filepath"
	"regexp"
	"runtime"
	"slices"
	"strings"
	"sync"
	"time"
)

//go:embed bundle/* installer.html installer.css installer.js
var fs embed.FS
var edition, toolHash, exe string
var mu sync.Mutex
var choice chan bool
var passwords chan string
var pauseUSB = 3 * time.Second
var last = time.Now()

type State struct {
	Block   int      `json:"block"`
	Stage   string   `json:"stage"`
	Edition string   `json:"edition"`
	Ports   []string `json:"ports"`
	Port    string   `json:"port"`
	Backup  string   `json:"backup"`
	Error   string   `json:"error"`
}

var s = State{Stage: "idle", Ports: []string{}}

func set(stage string)        { mu.Lock(); s.Stage = stage; mu.Unlock() }
func data(name string) []byte { v, e := fs.ReadFile(name); must(e); return v }
func read(name string) []byte { v, e := os.ReadFile(name); must(e); return v }

var ports = listPorts
var call = runUSB

func listPorts() []string {
	a := []string{}
	if runtime.GOOS == "windows" {
		b, e := exec.Command(filepath.Join(os.Getenv("SystemRoot"), "System32", "reg.exe"), "query", `HKLM\HARDWARE\DEVICEMAP\SERIALCOMM`).Output()
		if e == nil {
			a = append(a, regexp.MustCompile(`\bCOM[1-9][0-9]*\b`).FindAllString(string(b), -1)...)
		}
	} else {
		for _, pat := range []string{"/dev/cu.usbmodem*", "/dev/cu.usbserial*", "/dev/ttyACM*", "/dev/ttyUSB*"} {
			files, _ := filepath.Glob(pat)
			a = append(a, files...)
		}
	}
	slices.Sort(a)
	return slices.Compact(a)
}
func tool() string {
	if runtime.GOOS == "windows" {
		return filepath.Join(helperDir(), "python", "python.exe")
	}
	return filepath.Join(helperDir(), "python", "bin", "python3.12")
}
func usbCommand(ctx context.Context, args ...string) *exec.Cmd {
	return exec.CommandContext(ctx, tool(), append([]string{"-I", "-S", "-B", filepath.Join(helperDir(), "run.py")}, args...)...)
}
func helperDir() string {
	if runtime.GOOS == "darwin" {
		return filepath.Join(filepath.Dir(exe), "..", "Resources", "usb")
	}
	return filepath.Join(filepath.Dir(exe), "usb")
}
func treeHash(root string) (string, error) {
	var rows []string
	err := filepath.Walk(root, func(p string, info os.FileInfo, err error) error {
		if err != nil {
			return err
		}
		if info.IsDir() {
			return nil
		}
		rel, err := filepath.Rel(root, p)
		if err != nil {
			return err
		}
		var data []byte
		kind := "F"
		if info.Mode()&os.ModeSymlink != 0 {
			target, e := os.Readlink(p)
			if e != nil {
				return e
			}
			kind = "L"
			data = []byte(filepath.ToSlash(target))
		} else if info.Mode().IsRegular() {
			data, err = os.ReadFile(p)
			if err != nil {
				return err
			}
		} else {
			return fmt.Errorf("invalid USB file")
		}
		rows = append(rows, fmt.Sprintf("%s%x %s%c", kind, sha256.Sum256(data), filepath.ToSlash(rel), 0))
		return nil
	})
	if err != nil {
		return "", err
	}
	slices.Sort(rows)
	h := sha256.New()
	for _, row := range rows {
		h.Write([]byte(row))
	}
	return fmt.Sprintf("%x", h.Sum(nil)), nil
}
func validTool() bool {
	hash, err := treeHash(helperDir())
	return err == nil && hash == toolHash
}

type problem string

func esp(port string, args ...string) string {
	for attempt := 0; attempt < 3; attempt++ {
		if attempt > 0 {
			time.Sleep(pauseUSB * 2)
		}
		output, err := call(port, args...)
		if err == nil {
			return output
		}
		if args[0] == "write-flash" || attempt == 2 {
			detail := "USB-Fehler"
			for _, line := range strings.FieldsFunc(output, func(c rune) bool { return c == 10 || c == 13 }) {
				if strings.Contains(strings.ToLower(line), "error") || strings.Contains(line, "Failed") {
					detail = line
				}
			}
			if len(detail) > 220 {
				detail = detail[:220]
			}
			panic(problem(args[0] + " · " + detail))
		}
	}
	panic(problem("USB"))
}
func runUSB(port string, args ...string) (string, error) {
	check(validTool())
	ctx, cancel := context.WithTimeout(context.Background(), 12*time.Minute)
	defer cancel()
	prefix := []string{"--chip", "esp32s3", "--port", port, "--baud", "115200"}
	if args[0] == "rom-read" {
		prefix = append(prefix, "--no-stub")
		args[0] = "read-flash"
	}
	if args[0] == "read-flash" {
		prefix = append(prefix, "--after", "no-reset")
	}
	args = append(prefix, args...)
	cmd := usbCommand(ctx, args...)
	cmd.Env = append(os.Environ(), "NO_COLOR=1")
	b, e := cmd.CombinedOutput()
	return string(b), e
}
func identity(port string) string {
	text := esp(port, "flash-id")
	check(regexp.MustCompile(`(?i)flash size:\s*16MB\b`).MatchString(text))
	m := regexp.MustCompile(`(?i)MAC:\s*([a-f0-9]{2}(:[a-f0-9]{2}){5})\b`).FindStringSubmatch(text)
	check(len(m) > 1)
	return m[1]
}
func install(port, pw string) {
	defer func() {
		if why := recover(); why != nil {
			mu.Lock()
			s.Error = s.Stage
			if s.Stage == "backup" {
				s.Error += fmt.Sprintf(" Block %d", s.Block)
			}
			switch v := why.(type) {
			case problem:
				s.Error += " · " + string(v)
			case *os.PathError:
				s.Error += " · " + v.Op + " · " + v.Err.Error()
			}
			s.Stage = "error"
			mu.Unlock()
		}
	}()
	check(slices.Contains(ports(), port))
	id := identity(port)
	set("compile")
	dir, e := os.MkdirTemp("", "Nookik-")
	must(e)
	defer os.RemoveAll(dir)
	args := []string{"--flash-mode", "dio", "--flash-freq", "80m", "--flash-size", "16MB"}
	for i, name := range []string{"MiniFace.ino.bootloader.bin", "MiniFace.ino.partitions.bin", "boot_app0.bin", "app.tpl"} {
		b := data("bundle/" + name)
		if i == 3 {
			b = personalize(b)
		}
		p := filepath.Join(dir, fmt.Sprintf("part%d.bin", i))
		must(os.WriteFile(p, b, 0600))
		args = append(args, []string{"0x0", "0x8000", "0xe000", "0x10000"}[i], p)
	}
	set("backup")
	time.Sleep(pauseUSB)
	raw := filepath.Join(dir, "flash.bin")
	content := make([]byte, 16<<20)
	defer clear(content)
	const size = 512 << 10
	var fetch func(int, int, bool)
	fetch = func(offset, count int, rom bool) {
		mode := "read-flash"
		if rom {
			mode = "rom-read"
		}
		report, err := call(port, mode, fmt.Sprintf("0x%x", offset), fmt.Sprintf("0x%x", count), raw)
		if err != nil {
			os.Remove(raw)
			time.Sleep(pauseUSB)
			if count > 65536 {
				fetch(offset, count/2, false)
				fetch(offset+count/2, count/2, false)
				return
			}
			if !rom {
				fetch(offset, count, true)
				return
			}
			panic(problem(fmt.Sprintf("Lesefehler bei 0x%x auch im ROM-Modus", offset)))
		}
		if !strings.Contains(strings.ToLower(report), strings.ToLower(id)) {
			panic(problem("Gerät gewechselt"))
		}
		part := read(raw)
		must(os.Remove(raw))
		if len(part) != count {
			panic(problem("Unvollständiger Block"))
		}
		copy(content[offset:offset+count], part)
		clear(part)
	}
	for i := 0; i < len(content)/size; i++ {
		n := i
		if i == 0 {
			n = 5
		} else if i == 5 {
			n = 0
		}
		mu.Lock()
		s.Block = i + 1
		mu.Unlock()
		if i > 0 {
			time.Sleep(pauseUSB / 2)
		}
		fetch(n*size, size, false)
	}
	must(os.WriteFile(raw, content, 0600))
	time.Sleep(pauseUSB)
	result := esp(port, "verify-flash", "0x0", raw)
	must(os.Remove(raw))
	if !strings.Contains(strings.ToLower(result), strings.ToLower(id)) {
		panic(problem("Geräteprüfung fehlgeschlagen"))
	}
	if pw == "" {
		ch := make(chan string, 1)
		mu.Lock()
		passwords = ch
		s.Stage = "password"
		mu.Unlock()
		select {
		case pw = <-ch:
		case <-time.After(20 * time.Minute):
			set("expired")
			return
		}
		if pw == "" {
			set("expired")
			return
		}
	}
	set("encrypt")
	home, e := os.UserHomeDir()
	must(e)
	dest, e := os.MkdirTemp(home, "Nookik-")
	must(e)
	path := filepath.Join(dest, "backup.bin.age")
	backup(content, pw, path)
	clear(content)
	pw = ""
	ch := make(chan bool, 1)
	mu.Lock()
	choice = ch
	s.Backup = path
	s.Stage = "confirm"
	mu.Unlock()
	select {
	case ok := <-ch:
		if !ok {
			set("cancel")
			return
		}
	case <-time.After(5 * time.Minute):
		set("cancel")
		return
	}
	set("prewrite")
	check(identity(port) == id)
	time.Sleep(pauseUSB)
	set("write")
	esp(port, append([]string{"write-flash"}, args...)...)
	set("verify")
	time.Sleep(pauseUSB)
	check(identity(port) == id)
	time.Sleep(pauseUSB)
	esp(port, append([]string{"verify-flash"}, args...)...)
	set("done")
}
func idle() bool {
	return slices.Contains([]string{"idle", "expired", "ready", "cancel", "done", "error"}, s.Stage)
}
func api(w http.ResponseWriter, r *http.Request) {
	var d struct {
		Action, Port, Pw string
		Model            bool
	}
	if json.NewDecoder(http.MaxBytesReader(w, r.Body, 4096)).Decode(&d) != nil {
		w.WriteHeader(400)
		return
	}
	mu.Lock()
	defer mu.Unlock()
	last = time.Now()
	switch d.Action {
	case "status":
	case "scan":
		if idle() {
			s = State{Stage: "ready", Edition: edition, Ports: ports()}
			if !validTool() {
				s.Stage = "error"
				s.Error = "scan"
			}
		}
	case "prepare":
		if s.Stage == "ready" && d.Model && slices.Contains(s.Ports, d.Port) {
			s.Port = d.Port
			s.Stage = "probe"
			go install(d.Port, "")
		}
	case "protect":
		if s.Stage == "password" && len([]rune(d.Pw)) >= 12 && len(d.Pw) <= 1024 {
			s.Stage = "encrypt"
			passwords <- d.Pw
		}
	case "discard":
		if s.Stage == "password" {
			s.Stage = "canceling"
			passwords <- ""
		}
	case "yes", "no":
		if s.Stage == "confirm" {
			if d.Action == "yes" {
				s.Stage = "write"
			} else {
				s.Stage = "canceling"
			}
			choice <- d.Action == "yes"
		}
	case "quit":
		if idle() {
			s.Stage = "quit"
		}
	default:
		w.WriteHeader(400)
		return
	}
	w.Header().Set("Content-Type", "application/json")
	json.NewEncoder(w).Encode(s)
}
func handler(host, token string) http.HandlerFunc {
	return func(w http.ResponseWriter, r *http.Request) {
		w.Header().Set("Cache-Control", "no-store")
		w.Header().Set("Content-Security-Policy", "default-src 'none'; script-src 'self'; style-src 'self'; connect-src 'self'; frame-ancestors 'none'; base-uri 'none'; form-action 'none'")
		w.Header().Set("Referrer-Policy", "no-referrer")
		w.Header().Set("X-Content-Type-Options", "nosniff")
		if r.Host != host {
			w.WriteHeader(403)
			return
		}
		if r.Method == "POST" && r.URL.Path == "/api" && r.Header.Get("Origin") == "http://"+host && r.Header.Get("X-Session") == token {
			api(w, r)
			return
		}
		name := map[string]string{"/": "installer.html", "/app.css": "installer.css", "/app.js": "installer.js"}[r.URL.Path]
		if r.Method != "GET" || name == "" {
			w.WriteHeader(403)
			return
		}
		w.Header().Set("Content-Type", map[string]string{"html": "text/html", "css": "text/css", "js": "text/javascript"}[strings.TrimPrefix(filepath.Ext(name), ".")]+"; charset=utf-8")
		w.Write(data(name))
	}
}
func main() {
	var err error
	exe, err = os.Executable()
	must(err)
	if len(os.Args) == 2 && os.Args[1] == "--check" {
		check(validTool())
		personalize(data("bundle/app.tpl"))
		ctx, cancel := context.WithTimeout(context.Background(), 60*time.Second)
		defer cancel()
		reply, e := usbCommand(ctx, "version").CombinedOutput()
		must(e)
		check(strings.Contains(string(reply), "5.3.1"))
		fmt.Println(edition, "OK")
		return
	}
	s.Edition = edition
	l, e := net.Listen("tcp4", "127.0.0.1:0")
	must(e)
	host := l.Addr().String()
	token := rand.Text()
	url := "http://" + host + "/#" + token
	server := http.Server{Handler: handler(host, token), ReadTimeout: 8 * time.Second, WriteTimeout: 12 * time.Second}
	go server.Serve(l)
	var cmd *exec.Cmd
	switch runtime.GOOS {
	case "windows":
		cmd = exec.Command(filepath.Join(os.Getenv("SystemRoot"), "System32", "rundll32.exe"), "url.dll,FileProtocolHandler", url)
	case "darwin":
		cmd = exec.Command("/usr/bin/open", url)
	default:
		cmd = exec.Command("xdg-open", url)
	}
	go func() {
		if cmd.Run() != nil {
			fmt.Println("Lokaler Browserlink, bitte nicht teilen:", url)
		}
	}()
	for range time.Tick(time.Second) {
		mu.Lock()
		stop := s.Stage == "quit" || idle() && time.Since(last) > 3*time.Minute
		mu.Unlock()
		if stop {
			return
		}
	}
}
