#include <curl/curl.h>
#include <windows.h>
#include <cstdio>
#include <cstring>
static size_t discard(char*,size_t s,size_t n,void*) { return s*n; }
int main(int argc,char** argv) {
 char path[MAX_PATH]={}; GetModuleFileNameA(GetModuleHandleA("libcurl-x64.dll"),path,MAX_PATH);
 auto v=curl_version_info(CURLVERSION_NOW); std::printf("dll=%s\nversion=%s tls=%s\n",path,v->version,v->ssl_version);
 if(v->version_num!=0x081800 || !std::strstr(v->ssl_version,"LibreSSL/4.4.1")) return 1;
 curl_global_init(CURL_GLOBAL_DEFAULT); CURL* c=curl_easy_init();
 curl_easy_setopt(c,CURLOPT_URL,"https://curl.se/"); curl_easy_setopt(c,CURLOPT_CAINFO,argv[1]);
 curl_easy_setopt(c,CURLOPT_SSL_VERIFYPEER,1L); curl_easy_setopt(c,CURLOPT_SSL_VERIFYHOST,2L);
 curl_easy_setopt(c,CURLOPT_WRITEFUNCTION,discard); curl_easy_setopt(c,CURLOPT_TIMEOUT,20L);
 auto code=curl_easy_perform(c); long verify=-1; curl_easy_getinfo(c,CURLINFO_SSL_VERIFYRESULT,&verify);
 std::printf("curl_code=%d verify=%ld\n",int(code),verify); curl_easy_cleanup(c); curl_global_cleanup();
 return argc>2 ? (code==CURLE_SSL_CACERT_BADFILE ? 0:2) : (code==CURLE_OK && verify==0 ? 0:3);
}
