// SPDX-License-Identifier: MPL-2.0
package main

import (
	"bytes"
	"errors"
	"os"
	"strconv"
	"testing"
	"time"
)

func TestAdaptive(t *testing.T) {
	oldPorts, oldCall, oldPause, oldState := ports, call, pauseUSB, s
	defer func() { ports, call, pauseUSB, s = oldPorts, oldCall, oldPause, oldState }()
	pauseUSB = 0
	for _, mode := range []string{"success", "cancel", "swap", "badverify", "romfail", "writefail"} {
		t.Run(mode, func(t *testing.T) {
			home := t.TempDir()
			t.Setenv("HOME", home)
			t.Setenv("USERPROFILE", home)
			ports = func() []string { return []string{"test"} }
			var writes, verified, rom int
			checked := false
			call = func(port string, a ...string) (string, error) {
				info := "MAC: 12:34:56:78:90:12\nDetected flash size: 16MB"
				fail := errors.New("simulated failure")
				switch a[0] {
				case "read-flash", "rom-read":
					address, _ := strconv.ParseInt(a[1], 0, 32)
					size, _ := strconv.ParseInt(a[2], 0, 32)
					if address == 0x280000 {
						if a[0] == "read-flash" || mode == "romfail" {
							return "", fail
						}
						check(size == 65536)
						rom++
					}
					if mode == "swap" {
						return "changed", nil
					}
					block := make([]byte, size)
					for i := range block {
						block[i] = byte((int(address) + i) >> 16)
					}
					must(os.WriteFile(a[3], block, 0600))
				case "verify-flash":
					if a[1] == "0x0" {
						if mode == "badverify" {
							return "", fail
						}
						raw := read(a[2])
						check(len(raw) == 16<<20)
						for n := 0; n < 256; n++ {
							check(bytes.Equal(raw[n<<16:(n+1)<<16], bytes.Repeat([]byte{byte(n)}, 65536)))
						}
						checked = true
					} else {
						verified++
					}
				case "write-flash":
					writes++
					if mode == "writefail" {
						return "", fail
					}
				}
				return info, nil
			}
			s = State{Stage: "probe"}
			done := make(chan struct{})
			go func() { install("test", ""); close(done) }()
			timeout := time.After(45 * time.Second)
			for {
				select {
				case <-done:
					if mode == "success" {
						if writes != 1 || verified != 1 || !checked || rom != 1 || s.Stage != "done" {
							t.Fatal(s.Stage)
						}
					} else if mode == "writefail" {
						if writes != 1 || s.Stage != "error" {
							t.Fatal(writes)
						}
					} else if writes != 0 || mode == "cancel" && s.Stage != "cancel" || mode != "cancel" && s.Stage != "error" {
						t.Fatal(mode, s.Stage)
					}
					return
				case <-timeout:
					t.Fatal("timeout")
				case <-time.After(10 * time.Millisecond):
					mu.Lock()
					if s.Stage == "password" {
						s.Stage = "encrypt"
						passwords <- "test passphrase"
					}
					if s.Stage == "confirm" {
						s.Stage = "prewrite"
						choice <- mode != "cancel"
					}
					mu.Unlock()
				}
			}
		})
	}
}
