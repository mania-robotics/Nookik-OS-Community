// SPDX-License-Identifier: MPL-2.0
package main

import (
	"bytes"
	"crypto/ecdsa"
	"crypto/elliptic"
	"crypto/rand"
	"crypto/sha256"
	"crypto/x509"
	"crypto/x509/pkix"
	"encoding/binary"
	"encoding/pem"
	"filippo.io/age"
	"fmt"
	"io"
	"math/big"
	"os"
	"time"
)

func must(err error) {
	if err != nil {
		panic(err)
	}
}
func check(ok bool) {
	if !ok {
		panic("invalid data")
	}
}
func fill(b []byte, tag string, v []byte) {
	i := bytes.Index(b, []byte(tag))
	check(i >= 0 && bytes.Count(b, []byte(tag)) == 1)
	n := bytes.IndexByte(b[i:], 0)
	check(n >= len(v))
	clear(b[i : i+n])
	copy(b[i:], v)
}
func personalize(b []byte) []byte {
	k, e := ecdsa.GenerateKey(elliptic.P256(), rand.Reader)
	must(e)
	serial, e := rand.Int(rand.Reader, new(big.Int).Lsh(big.NewInt(1), 120))
	must(e)
	now := time.Now()
	cert := &x509.Certificate{SerialNumber: serial, Subject: pkix.Name{CommonName: "nookik.local"}, DNSNames: []string{"nookik.local"}, NotBefore: now.Add(-time.Hour), NotAfter: now.AddDate(1, 0, 0), KeyUsage: x509.KeyUsageDigitalSignature, ExtKeyUsage: []x509.ExtKeyUsage{x509.ExtKeyUsageServerAuth}}
	der, e := x509.CreateCertificate(rand.Reader, cert, cert, &k.PublicKey, k)
	must(e)
	key, e := x509.MarshalPKCS8PrivateKey(k)
	must(e)
	fill(b, "NK_KEY_11", pem.EncodeToMemory(&pem.Block{Type: "PRIVATE KEY", Bytes: key}))
	fill(b, "NK_CRT_11", pem.EncodeToMemory(&pem.Block{Type: "CERTIFICATE", Bytes: der}))
	h := sha256.Sum256(der)
	fill(b, "NK_TLS_11", []byte(fmt.Sprintf("TLS  % X", h[:8])))
	pos := 24
	xor := byte(0xef)
	for i := 0; i < int(b[1]); i++ {
		n := int(binary.LittleEndian.Uint32(b[pos+4:]))
		pos += 8
		for _, v := range b[pos : pos+n] {
			xor ^= v
		}
		pos += n
	}
	end := (pos + 16) &^ 15
	check(end+32 == len(b) && b[23] == 1)
	b[end-1] = xor
	sum := sha256.Sum256(b[:end])
	copy(b[end:], sum[:])
	return b
}
func backup(raw []byte, pw, path string) {
	check(len(raw) == 16<<20)
	r, e := age.NewScryptRecipient(pw)
	must(e)
	var buf bytes.Buffer
	w, e := age.Encrypt(&buf, r)
	must(e)
	_, e = w.Write(raw)
	must(e)
	must(w.Close())
	must(os.WriteFile(path, buf.Bytes(), 0600))
	cipher, e := os.ReadFile(path)
	must(e)
	id, e := age.NewScryptIdentity(pw)
	must(e)
	stream, e := age.Decrypt(bytes.NewReader(cipher), id)
	must(e)
	plain, e := io.ReadAll(io.LimitReader(stream, 1+16<<20))
	must(e)
	check(bytes.Equal(raw, plain))
}
