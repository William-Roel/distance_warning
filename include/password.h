#ifndef PASSWORD_H
#define PASSWORD_H

#include <stdint.h>

#define PASSWORD_LENGTH 6 // the length of the password

typedef enum{
    PASSWORD_INCORRECT,
    PASSWORD_CORRECT,
    PASSWORD_NOT_ENOUGH
}verify;
// The place where the password is displayed on the LCD
#define PASSWORD_DISPLAY_LINE 2
#define PASSWORD_DISPLAY_POSITION 5

uint8_t password_add_digit(uint8_t digit);
uint8_t password_remove_digit(void);
uint8_t password_clear_all(void);
uint8_t password_get_count(void);
uint8_t password_astheris(void);
uint8_t password_storage(void);
uint8_t password_verify(void);

#endif // PASSWORD_H