// SPDX-License-Identifier: MPL-2.0
package main

import (
	"bytes"
	"crypto/sha256"
	"crypto/tls"
	"crypto/x509"
	"net/http/httptest"
	"os"
	"path/filepath"
	"strings"
	"testing"
)

func TestTemplate(t *testing.T) {
	b := data("bundle/app.tpl")
	if bytes.Contains(b, []byte("BEGIN PRIVATE KEY-----\nM")) {
		t.Fatal("key in template")
	}
	a := personalize(b)
	b = personalize(data("bundle/app.tpl"))
	if bytes.Equal(a, b) {
		t.Fatal("reused key")
	}
	digest := sha256.Sum256(a[:len(a)-32])
	if !bytes.HasSuffix(a, digest[:]) {
		t.Fatal("digest")
	}
	extract := func(tag string) []byte {
		i := bytes.Index(a, []byte("-----BEGIN "+tag+"-----\nM"))
		if i < 0 {
			t.Fatal(tag)
		}
		return a[i : i+bytes.IndexByte(a[i:], 0)]
	}
	pair, e := tls.X509KeyPair(extract("CERTIFICATE"), extract("PRIVATE KEY"))
	must(e)
	c, e := x509.ParseCertificate(pair.Certificate[0])
	must(e)
	must(c.VerifyHostname("nookik.local"))
	if dir := os.Getenv("NK_LOCAL_TEST"); dir != "" {
		must(os.WriteFile(filepath.Join(dir, "check.bin"), a, 0600))
		backup(make([]byte, 16<<20), "sample-test-only", filepath.Join(dir, "check.age"))
	}
}
func TestGuard(t *testing.T) {
	for _, key := range []string{"wrong", "test"} {
		r := httptest.NewRequest("POST", "http://localhost/api", strings.NewReader(`{"action":"status"}`))
		r.Header.Set("Origin", "http://localhost")
		r.Header.Set("X-Session", key)
		w := httptest.NewRecorder()
		handler("localhost", "test")(w, r)
		if (w.Code == 200) != (key == "test") {
			t.Fail()
		}
	}
}
