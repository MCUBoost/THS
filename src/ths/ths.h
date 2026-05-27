#ifndef THS_H
#define THS_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ths *ths_t;

#define THS_MAX_INSTANCES 3

ths_t ths_create(void);
void ths_destroy(ths_t *self);
int ths_get_temperature(ths_t self);
int ths_get_humidity(ths_t self);

#ifdef __cplusplus
}
#endif

#endif /* THS_H */
