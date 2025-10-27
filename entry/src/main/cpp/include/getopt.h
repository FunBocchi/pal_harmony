//
// Created on 2025/10/25.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_0_GETOPT_H
#define PAL_HARMONY_1_0_GETOPT_H
#define opterr PAL_opterr
#define optind PAL_optind
#define optopt PAL_optopt
#define optreset PAL_optreset
#define optarg PAL_optarg
#define getopt PAL_getopt

extern int opterr;
extern int optind;
extern int optopt;
extern int optreset;
extern char *optarg;

int getopt(int nargc, char *const *nargv, const char *ostr);
#endif // PAL_HARMONY_1_0_GETOPT_H
