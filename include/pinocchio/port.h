#ifndef _INCLUDE_GPIO_STANDARDS_H
#define _INCLUDE_GPIO_STANDARDS_H

#if __cplusplus >= 202002L
#define _gpiolib_constinit constinit
#else
#define _gpiolib_constinit
#endif

#if defined GPIOLIB_FLAG_NOEXCEPT
#define GPIOLIB_NOEXCEPT true
#else
#define GPIOLIB_NOEXCEPT false
#endif

#define gpiolib_noexcept noexcept(GPIOLIB_NOEXCEPT)

#if defined(ESP32) || defined(ESP8266)
#define ISR_ATTR IRAM_ATTR
#else
#define ISR_ATTR
#endif

#endif /* _INCLUDE_GPIO_STANDARDS_H */
