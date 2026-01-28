

void SendDisplayNibble(unsigned char nibble);
void  SendDisplayByte(unsigned char byte);
void SendInstructionNibble(unsigned char nibble);
void SendInstructionByte(unsigned char byte);
void to_line2(void);
void to_line3(void);
void to_line4(void);
void to_line1(void);
void to_end(void);
void to_line(int a);
void LCD_init(void);
void LCD_print_char(char cha);
void LCD_print_input(char *input);
void LCD_print_answer(char *ans);
void LCD_clear();
void LCD_goto(int pos);
void setCustomChar(unsigned char address, unsigned char pattern[8]);
void graph_init(void);
void openingCG(void);