// SPDX-License-Identifier: MPL-2.0
package main

import (
	"os"
	"path/filepath"
	"testing"
)

func TestHelperFiles(t *testing.T) {
	dir := t.TempDir()
	file := filepath.Join(dir, "module")
	write := func(p, s string) {
		if err := os.WriteFile(p, []byte(s), 0600); err != nil {
			t.Fatal(err)
		}
	}
	hash := func() string {
		h, e := treeHash(dir)
		if e != nil {
			t.Fatal(e)
		}
		return h
	}
	write(file, "good")
	want := hash()
	write(file, "bad")
	if hash() == want {
		t.Fatal("change missed")
	}
	write(file, "good")
	if hash() != want {
		t.Fatal("unstable")
	}
	write(file+".extra", "extra")
	if hash() == want {
		t.Fatal("addition missed")
	}
}
