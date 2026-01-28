#include "pll.h"
//#include "initialise.h"
#include "port_define.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include "sugercane_chopper.h"
#include "LCD.h"

//function define
void equal(char *str, char *buf);

//global variable
char knot_std[60]={0};
char knot1[60]={0};
char knot2[60]={0};
char knot3[60]={0};
char knot4[60]={0};
  float ans;
	char input_null[60]={ 0 };
	char calculator_input[60];
	char input_buffer[70];
	char input_display_buffer[20];
	char out_null[20]={ 0 };
	char output_display[20];
	//int lcd_pos=0;
//int *p = &lcd_pos;
	int c_in_pos;
//int *q = &c_in_pos;

//port initiallise
void init_ports(void){volatile unsigned long delay;

	SYSCTL_RCGC2_R |= 0x00000008;     // 1) D clock
  delay = SYSCTL_RCGC2_R;           // delay 
  GPIO_PORTD_LOCK_R = 0x4C4F434B;   // 2) unlock PortD PD0  
  GPIO_PORTD_CR_R = 0x8F;           // allow changes to PD3-0 PD7      
  GPIO_PORTD_AMSEL_R = 0x00;        // 3) disable analog function
  GPIO_PORTD_PCTL_R = 0x00000000;   // 4) GPIO clear bit PCTL  
  GPIO_PORTD_DIR_R = 0x8F;          // 5) PD0,PD3,PD2,PD1, PD7 output   
  GPIO_PORTD_AFSEL_R = 0x00;        // 6) no alternate function
  GPIO_PORTD_DEN_R = 0x8F;          // 7) enable digital pins PD3-PD0
	
	SYSCTL_RCGC2_R |= 0x00000010;     // 1) E clock
  delay = SYSCTL_RCGC2_R;           // delay 
	GPIO_PORTE_LOCK_R = 0x4C4F434B;   // 2) unlock  
  GPIO_PORTE_CR_R = 0x0F;           // allow changes to PE3-0       
  GPIO_PORTE_AMSEL_R = 0x00;        // 3) disable analog function
  GPIO_PORTE_PCTL_R = 0x00000000;   // 4) GPIO clear bit PCTL  
  GPIO_PORTE_DIR_R = 0x00;          // 5) PE0-3 output   
  GPIO_PORTE_AFSEL_R = 0x00;        // 6) no alternate function
  GPIO_PORTE_PDR_R = 0x0F;          //     enable pull down resistors for PE0-3 
  GPIO_PORTE_DEN_R = 0x0F;          // 7) enable digital pins PE3-PE0
	
  SYSCTL_RCGC2_R |= 0x00000002;     // 1) B clock
  delay = SYSCTL_RCGC2_R;           // delay 
	GPIO_PORTB_LOCK_R = 0x4C4F434B;   // 2) unlock   
  GPIO_PORTB_CR_R = 0x0F;           // allow changes to PB4-0       
  GPIO_PORTB_AMSEL_R = 0x00;        // 3) disable analog function
  GPIO_PORTB_PCTL_R = 0x00000000;   // 4) GPIO clear bit PCTL  
  GPIO_PORTB_DIR_R = 0x0F;          // 5) PB0-4 output   
  GPIO_PORTB_AFSEL_R = 0x00;        // 6) no alternate function
  GPIO_PORTB_DEN_R = 0x0F;          // 7) enable digital pins PB3-PB0
	
	SYSCTL_RCGC2_R |= 0x00000001;     // 1) A clock
  delay = SYSCTL_RCGC2_R;           // delay 
	GPIO_PORTA_LOCK_R = 0x4C4F434B;   // 2) unlock  
  GPIO_PORTA_CR_R = 0x0C;           // allow changes to PA2-3     
  GPIO_PORTA_AMSEL_R = 0x00;        // 3) disable analog function
  GPIO_PORTA_PCTL_R = 0x00000000;   // 4) GPIO clear bit PCTL  
  GPIO_PORTA_DIR_R = 0x0C;          // 5) PA2,PA3 output   
  GPIO_PORTA_AFSEL_R = 0x00;        // 6) no alternate function
  GPIO_PORTA_DEN_R = 0x0C;          // 7) enable digital pins PA2-3
	
	SYSCTL_RCGC2_R |= 0x00000020;     // 1) F clock
  delay = SYSCTL_RCGC2_R;           // delay   
  GPIO_PORTF_LOCK_R = 0x4C4F434B;   // 2) unlock PortF PF0  
  GPIO_PORTF_CR_R |= 0x1F;           // allow changes to PF4-0       
  GPIO_PORTF_AMSEL_R &= 0x00;        // 3) disable analog function
  GPIO_PORTF_PCTL_R &= 0x00000000;   // 4) GPIO clear bit PCTL  
  GPIO_PORTF_DIR_R &= ~0x11;          // 5.1) PF4,PF0 input, 
  GPIO_PORTF_DIR_R |= 0x08;          // 5.2) PF3 output  
  GPIO_PORTF_AFSEL_R &= 0x00;        // 6) no alternate function
  GPIO_PORTF_PUR_R |= 0x11;          // enable pullup resistors on PF4,PF0       
  GPIO_PORTF_DEN_R |= 0x1F;          // 7) enable digital pins PF4-PF0     
}	





//keypad mapping

char keypad1[4][4]={{'1','2','3','+'},
                    {'4','5','6','-'},
                    {'7','8','9','*'},
                    {'\0','0','=','/'}};
char keypad2[4][4]={{'^','\0','\0','('},
                    {'\0','\0','\0',')'},
                    {'\0','\0','\0','E'},
                    {'\0','C','B','.'}};
int shifted=-1;


int keypad_break(){
    GPIO_PORTD_DATA_R |= 0x0F;
	  unsigned long input=GPIO_PORTE_DATA_R;
	  if(input){
		  return 1;
		}else{
		  return 0;
		}
}

int keypad_scan(){
    unsigned long input;
	  int itor;
    //int line;
	  unsigned char output=0x10;
    for(itor=4; itor>=1; itor--){
      output=output>>1;		
			GPIO_PORTD_DATA_R &= ~0x0F;
			GPIO_PORTD_DATA_R |= output;
			delay_us(40);
			input=GPIO_PORTE_DATA_R;
			if(input==0x01){
			   return itor+12;
			}else if(input==0x02){
			   return itor+8;
			}else if(input==0x04){
			   return itor+4;
			}else if(input==0x08){
			   return itor;
			}
		}
		return 0;
}										

int keypad_map(int in, int c_in_pos){//process the key pressed, while telling the main with flag of what is done
	  int col;
	  int row=3-(in-1)/4;
	  in=in+3;
	  col=in-in/4*4;
	  in=in-3;
	  int flag=0;
	  int itor;
	  if (shifted){	
       
        if(in==13||in==16||in==12||in==8||in==4){
				  calculator_input[c_in_pos]=keypad2[row][col];
					flag=1;
					LCD_clear(); 
					LCD_print_input(calculator_input);
				}else if(in==1){
				  shifted=0;
				}else if(in==2){
				  LCD_clear(); 
					for(itor=c_in_pos;itor>=0;itor--){
					   calculator_input[itor]='\0';
					}
					flag=-2;
					shifted=0;
					//LCD_print_input(calculator_input);
				}else if(in==14){
					 if(c_in_pos>0){
				     calculator_input[c_in_pos-1]='\0';
						 flag=-1; 
						 LCD_clear(); 
						 LCD_print_input(calculator_input);
					 }
				}else if(in==3){					
				  shifted=0; //equal(calculator_input, input_buffer);
					flag=3;
				}				
	  	}else{
		    if(in==1){                                                                                                  
				  shifted=1;
        }else if(in==3){					
				  //equal(calculator_input, input_buffer);
					flag=3;
				}else{
				  calculator_input[c_in_pos]=keypad1[row][col];
					flag=1;
					LCD_clear();
					LCD_print_input(calculator_input);
			 }
		}			
			
		  return flag;
		  /* flag=1   add charactor to str,
		     flag=0   no change to str,
		     flag=-1  remove last character of str,
		     flag=-2  str reset to{0},
		     flag=3   no change to str, do calculation*/
}										
										
										


											
//keypad function										
										
void equal(char *str, char *buf){
	ans=bracket_calculator(str, buf, knot1, knot2, knot3, knot4, knot_std);
	float2str(ans,output_display,4);
	LCD_print_char('a');
	LCD_print_answer(output_display);
	LCD_print_char('b');
	strcpy(output_display, out_null);
	LCD_goto(c_in_pos);
}


										


	

int main(){
	
	//system initialise
	PLL_Init();
	SysTick_Init();
	init_ports();
	LCD_init();
	delay_us(950);
	graph_init();
	delay_us(940);
	LCD_clear();
	c_in_pos=0;
	strcpy(calculator_input, input_null);
	shifted=0;
	//variables initialise


	int breek;
	int key;
	int key_flag;

	
	
	openingCG();
  
	
	
  while(1){
	  breek=keypad_break();
		//LCD_print_char(keypad1[2][0]);
		if(breek){
		  key=keypad_scan();
			key_flag=keypad_map(key, c_in_pos);
			
			if(key_flag==3){
			 ans=bracket_calculator(calculator_input, input_buffer, knot1, knot2, knot3, knot4, knot_std);
	     float2str(ans,output_display,4);
	     LCD_print_answer(output_display);
	     strcpy(output_display, out_null);
       LCD_goto(c_in_pos);
			}else if(key_flag<-1){
			 c_in_pos=0;
			}else{
			 c_in_pos+=key_flag;
			}
			
      		
			
		}
		if(shifted){
			 //GPIO_PORTF_DATA_R |= 0x0C;
			 GPIO_PORTD_DATA_R |= 0x80;
			}else{
			// GPIO_PORTF_DATA_R &= ~0x0C;
	  	 GPIO_PORTD_DATA_R &= ~0x80;
			}
    delay_us(145000);//145ms
	}
	
  return 0;
}