# curl 8.24.0_1 Windows x64 snapshot qualification

Checked 2026-12-14. This is the complete, byte-preserved extracted official
curl Windows x64 archive, plus this qualification directory. No old snapshot
repository or pin was modified. No local patches or rebuilds were applied.

## Provenance

- Archive: https://curl.se/windows/dl-8.24.0_1/curl-8.24.0_1-win64-mingw.zip
- SHA256: `12ebcfb9d525207a0857bebbaa06e7d5864cce0c862ea8b26aaa58ee70698d4a`
- Matched https://curl.se/windows/dl-8.24.0_1/hashes.txt
- Detached signature: same archive URL plus `.asc` (retained here).
- GnuPG reported GOODSIG and VALIDSIG with fingerprint
  `EBA078940BD50EFA4E5375F2E4B104AE5C1DC392`.
- Public key was downloaded from
  https://raw.githubusercontent.com/curl/curl-for-win/main/sign-pkg-public.asc
  as linked by that upstream repository's README. Key retained here.
  This verifies the signature mathematically against the upstream-published
  key; independent signer identity and web-of-trust certification were not
  established (GnuPG TRUST_UNDEFINED).
- Source release tag curl-8_24_0 in curl/curl: annotated tag object
  `c380a273054602bca11c99541e31e14b8570a5e4`, peeled commit
  `e84766b621302deca6061aa5687a24e73bfaabbe`. The source tag header
  reports `8.24.0-DEV`; the distributed binary reports `8.24.0`.
- BUILD-MANIFEST.txt and BUILD-HASHES.txt are preserved upstream metadata;
  the downstream probe is not a reproducible-build verification.

## ABI and runtime checks

- DLL: `bin/libcurl-x64.dll`, PE x86-64, libcurl 8.24.0.
- Import library: `lib/libcurl.dll.a`; headers: `include/curl/`.
- DLL SHA256: `c4eb7c87fa30fe72a46bebf14a82a4407b1a3794a4cdb6b687c876ef5f9fbeeb`.
- Import library SHA256: `d289f0ed86af7a7da27439e3d0acbce29f072f9bbb3c842fafe4c2a08611f41b`.
- TLS backend: LibreSSL/4.4.1 (curl executable and native linked probe).
- DLL imports: Windows UCRT api-ms-win-crt-*; WLDAP32, Normaliz, bcrypt,
  CRYPT32, Secur32, WS2_32, IPHLPAPI, KERNEL32 and USER32. No external
  libssl/libcrypto, libstdc++ or libgcc DLL import was observed.
- A MinGW GCC 15.2 C++17 application linked the import library and ran
  with PATH containing only Windows/System32 and Windows. GetModuleFileNameA
  confirmed that libcurl was loaded from beside the application.
- Native probe HTTPS https://curl.se/ with explicit downloaded Mozilla CA
  bundle, peer verification 1, hostname verification 2: CURLE_OK,
  SSL_VERIFYRESULT=0. Missing CA file: CURLE_SSL_CACERT_BADFILE (77).
- The probe was linked with -static-libgcc -static-libstdc++; no compiler
  runtime directory was needed in PATH. This does not claim that unrelated
  host libraries or MSVC/static archive configurations have been qualified.
- No CA bundle is silently added: applications must provision a trusted
  CA bundle explicitly, or deliberately configure supported native trust.
  Loopback TLS policy checks belong to the consuming client test suite.

## Licenses and advisories

All upstream licenses are retained: root COPYING.txt and dep/ license files
for brotli, libpsl, LibreSSL, libssh2, nghttp2, nghttp3, ngtcp2, psl, trurl,
zlibng and zstd. These cover the bundled dependencies listed in the
preserved BUILD-MANIFEST.txt; Windows system DLLs are OS prerequisites.

https://curl.se/docs/vuln-8.24.0.html reported no published curl security
vulnerabilities for this version at the check date. This is a point-in-time
upstream statement, not an assurance of absence of defects or a complete
independent audit of every bundled third-party component. Future advisories
must be monitored before deployment. Consult each bundled project's current
advisories and release notes for deployment-specific exposure.
