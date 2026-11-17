#include "password.h"
#include "lcd.h"

// Create an empty array to store the length of password, initialized to 0
static uint8_t password_digits[PASSWORD_LENGTH] = {}; 
static uint8_t password_counter = 0; // Counter to keep track of the number of digits entered
static uint8_t correct_password[PASSWORD_LENGTH] = {};

// Function to add a digit to the password array
uint8_t password_add_digit(uint8_t digit) {
    if (password_counter < PASSWORD_LENGTH) {
        // Set cursor to the 6th position of the 1st line on the LCD
        // Thats where the password will be displayed
        lcd_set_cursor(PASSWORD_DISPLAY_LINE, PASSWORD_DISPLAY_POSITION + password_counter); 
        lcd_byte_send(digit + '0', 1); // Display the entered digit

        // Store the digit in the password array
        password_digits[password_counter] = digit;
        password_counter++; // Increment the counter
        return 1; // Successfully added digit
    } else {
        return 0; // Cannot add more digits, array is full 
    }   
}
// Function to remove the last digit from the password array
uint8_t password_remove_digit(void) {
    if (password_counter > 0) {
        lcd_set_cursor(PASSWORD_DISPLAY_LINE, PASSWORD_DISPLAY_POSITION + password_counter - 1);
        lcd_byte_send(' ', 1); // Display a space to clear the digit
        password_counter--; // Decrement the counter
        password_digits[password_counter] = 0; // Clear the last digit
        return 1; // Successfully removed digit
    } else {
        return 0; // Cannot remove digit, array is empty
    }
}

// Function to clear all digits from the password array
uint8_t password_clear_all(void) {
    lcd_set_cursor(PASSWORD_DISPLAY_LINE, PASSWORD_DISPLAY_POSITION);
    for (uint8_t i = 0; i < PASSWORD_LENGTH; i++) {
        password_digits[i] = 0; // Clear each digit
        lcd_byte_send(' ', 1); // Display a space to clear a digit on the LCD
    }
    password_counter = 0; // Reset the counter
    return 1; // Successfully cleared all digits
}

// Funtion to draw 5 '*' in the left and right password
uint8_t password_astheris(void){
    lcd_set_cursor(2,0);
    for(uint8_t left = 0; left < 5; left++){
        lcd_byte_send('*', 1);
    }
    lcd_set_cursor(2,11);
    for(uint8_t right = 0; right < 5; right++){
        lcd_byte_send('*', 1);
    }
    return 1;
}

// Function to count how many digits are entered
uint8_t password_get_count(void){
    return password_counter;
}

uint8_t password_storage(void){
    if(password_counter < PASSWORD_LENGTH){
        return 0; // Failed when not enough 6-digits 
    }
    for(uint8_t i = 0; i < PASSWORD_LENGTH; i++){
        correct_password[i] = password_digits[i];     
    }
    password_clear_all();
    return 1;
}

// Function to check password whether correct or not
uint8_t password_verify(void){
    if(password_counter != PASSWORD_LENGTH){
        return PASSWORD_NOT_ENOUGH; //Not enough digits
    }
    else{
        for(uint8_t i = 0; i < PASSWORD_LENGTH; i++){
            if(password_digits[i] != correct_password[i]){
                return PASSWORD_INCORRECT; // Incorrect password
            }                
        }
        return PASSWORD_CORRECT; // Password input correct
    }
}


