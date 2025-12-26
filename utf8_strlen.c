#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 2048  // Maximum length of input string in bytes

// Given a char[] representing a UTF-8 encoded string,
// return the number of UTF-8 codepoints (characters) in the string.
// The input will always be valid UTF-8 and will not exceed 2048 bytes.
int32_t utf8_strlen(char str[]) {
    // TODO: Implement this function
    int count = 0; 
    int len = strlen(str);
    for (int i =0; i < len; ){
    	unsigned char c = str[i]; 

	if ((c & 0b10000000) == 0b00000000){
		i += 1; 
	} else if ((c & 0b11100000) == 0b11000000){
		i +=2;
	} else if ((c & 0b11110000) == 0b11100000){
		i +=3;
	} else if ((c & 0b11111000) == 0b11110000){
		i +=4;
	} else{
		i +=1;
	}
	count ++;
    }
    return count; 
}

int main() {
    char input[MAX_LENGTH];  // Buffer for input string (max 2048 bytes)
    
    while (fgets(input, sizeof(input), stdin)) {
        // Remove trailing newline if present
        char* newline = strchr(input, '\n');
        if (newline) *newline = '\0';
        
        // Get and print the string length
        int32_t result = utf8_strlen(input);
        printf("%d\n", result);
    }
    
    return 0;
}
