#ifndef CKENGINE_H
#define CKENGINE_H

#ifdef __cplusplus
extern "C" {
#endif

#define CKENGINE_VERSION "0.1.0"

int ckengine_init(void);
void ckengine_shutdown(void);

const char *ckengine_get_version(void);

#ifdef __cplusplus
}
#endif

#endif