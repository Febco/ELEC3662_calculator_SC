#include "port_define.h"
#include <string.h>
#include "pll.h"
//LCD related


void SendDisplayNibble(unsigned char nibble){
    GPIO_PORTB_DATA_R = nibble;       // Send nibble to data pins
    GPIO_PORTA_DATA_R = 0x08;         // RS = 1 (Instruction mode)
    GPIO_PORTA_DATA_R |= 0x04;        // Set Enable high
    delay_us(1);                      // Short pulse
    GPIO_PORTA_DATA_R &= ~0x04;       // Set Enable low
    delay_us(100);                     // Delay for LCD to process
}
void  SendDisplayByte(unsigned char byte) {
	  SendDisplayNibble((byte & 0xF0) >> 4);  // Upper nibble
    SendDisplayNibble(byte & 0x0F);         // Lower nibble
	  delay_us(80);//80us>38us
}
void SendInstructionNibble(unsigned char nibble) {
    GPIO_PORTB_DATA_R = nibble;       // Send nibble to data pins
    GPIO_PORTA_DATA_R &= ~0x08;       // RS = 0 (Instruction mode)
    GPIO_PORTA_DATA_R |= 0x04;        // Set Enable high
    delay_us(1);                      // Short pulse
    GPIO_PORTA_DATA_R &= ~0x04;       // Set Enable low
    delay_us(120);                     // Delay for LCD to process
}
void SendInstructionByte(unsigned char byte) {
    SendInstructionNibble((byte & 0xF0) >> 4);  // Upper nibble
    SendInstructionNibble(byte & 0x0F);         // Lower nibble
	  delay_us(200);
}
void to_line2(void){//when know which line to go to
    SendInstructionByte(0xC0);
}
void to_line3(void){
    SendInstructionByte(0x94);
}
void to_line4(void){
    SendInstructionByte(0xD4);
}
void to_line1(void){
    SendInstructionByte(0x80);
}
void to_end(void){
    SendInstructionByte(0xE7);
}
void to_line(int a){//when used in loop or condition
    switch(a){
			case 1: to_line1(); break;
			case 2: to_line2(); break;
			case 3: to_line3(); break;
			case 4: to_line4(); break;
		}
}



void LCD_init(void){
    delay_us(16000);  // Wait > 15 ms after power-on
    SendInstructionNibble(0x03);
    delay_us(5000);   // Wait > 4.1 ms
    SendInstructionNibble(0x03);
    delay_us(160);    // Wait > 0.1ms
    SendInstructionNibble(0x03);
    delay_us(50);     
    SendInstructionNibble(0x02);  // Enter 4-bit mode

    // Continue initialisation
    SendInstructionByte(0x28);  // Function set: 2-line, 5x8 font
    SendInstructionByte(0x08);  // Display OFF
    SendInstructionByte(0x0F);  // Display ON, cursor ON
    SendInstructionByte(0x01);  // Clear display
    SendInstructionByte(0x06);  // Entry mode set: Increment, no shift
}

void LCD_print_char(char cha){
      if(cha=='*'){
					 SendDisplayByte(0xB7);
			}else if(cha=='/'){
					 SendDisplayByte(0xB8);
			}else if(cha=='~'){
				   SendDisplayByte(0x2D);
			}else{SendDisplayByte(cha);}
}

void LCD_clear(){
    SendInstructionByte(0x01);  // Clear display
    SendInstructionByte(0x06);  // Entry mode set: Increment, no shift	
    to_line1();  // go back to register 0x00  
}

void LCD_print_input(char *input){
	  int len=strlen(input);
	  int rounds=len/20;
	  int rem=len%20;
	  int itor;
	  if (rounds>0){
		    for(itor=0; itor<rounds; itor++){
				    to_line(itor+1);
					  //getSubstring(input, 0, 20, buffer);
					 for(itor=0; itor<20; itor++){
						 delay_us(250);
					  if(input[itor]=='*'){
						  SendDisplayByte(0xB7);
						}else if(input[itor]=='/'){
						  SendDisplayByte(0xB8);
						}else{SendDisplayByte(input[itor]);}
					 }
				}
		}
		to_line(rounds+1);
		//getSubstring(input, 20*rounds, rem+20*rounds, buffer);
	  for(itor=0+20*rounds; itor<len; itor++){
						 delay_us(250);
			if(input[itor]=='*'){
						  SendDisplayByte(0xB7);
			}else if(input[itor]=='/'){
						  SendDisplayByte(0xB8);
			}else{SendDisplayByte(input[itor]);}
		}
}

void LCD_print_answer(char *ans){
    int len = strlen(ans);
	  int itor;
	  to_end();
	  SendInstructionByte(0x04);
	  for (itor=len-1;itor>=0;itor--){
			delay_us(250);
			LCD_print_char(ans[itor]);
		}
		SendInstructionByte(0x06);
}

void LCD_goto(int pos){
    int res=pos-pos/20*20;
	  int line=pos/20;
	  unsigned char posi;
	  switch(line){
			case 0: posi=0x00+res;break;
			case 1: posi=0xC0+res;break;
			case 2: posi=0x94+res;break;
			case 3: posi=0xD4+res;break;
		}
		SendInstructionByte(posi);
}

void setCustomChar(unsigned char address, unsigned char *pattern) {
	  int i;
    SendInstructionByte(0x40 | address<<3 );  // Set CGRAM address
    for ( i = 0; i < 8; i++) {
        SendDisplayByte(pattern[i]);  // Write 8-byte pattern
    }
} 

void graph_init(void) {
    unsigned char char0[8] = {0x0E, 0x0A, 0x0E, 0x05, 0x0F, 0x14, 0x06, 0x19};
    unsigned char char1[8] = {0x0E, 0x0A, 0x0E, 0x04, 0x0E, 0x15, 0x04, 0x0A};
    unsigned char char2[8] = {0x0E, 0x0A, 0x0E, 0x15, 0x1F, 0x04, 0x0E, 0x0A};

    setCustomChar(0x01, char0);  // Custom character 0
		//delay_us(10000);
    setCustomChar(0x02, char1);  // Custom character 1
		//delay_us(10000);
    setCustomChar(0x03, char2);  // Custom character 2
		//delay_us(10000);
}


void openingCG(void){
    int itor;
	  int jtor;
	  for (itor=0; itor<10; itor++){
		  
				LCD_print_char(0x02);			
			  LCD_print_char(0x01);			
		delay_us(500000);
		
		
		}
    LCD_clear();
}