#ifndef _LCOM_UTILS_H_
#define _LCOM_UTILS_H_

#include <lcom/lcf.h>

typedef void* DriverData;
typedef void* UserData; 

typedef int (*callback_t)(DriverData, UserData);

#endif /* _LCOM_UTILS_H */
