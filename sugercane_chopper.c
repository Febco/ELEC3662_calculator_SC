#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

float third_order_sugercane_chopper(char *str, char *knot1, char *std);
float second_order_sugercane_chopper(char *str, char *knot2, char *knot3, char *std);
float first_order_sugercane_chopper(char *str, char *knot1, char *knot2, char *knot3, char *std);

void getSubstring(const char *str, int start, int end,
                  char *result) { // end not reached
	int i;
  for (i = 0; i < (end - start); i++) {
    result[i] = str[start + i];
  }
  result[(end - start)] = '\0'; // Null-terminate the result
}


void delete_chars(char *str, int pos, int n) {
	int i;
  int len = strlen(str);
  if (pos + n - 1 < len) {
    for ( i = pos; i < len; i++) {
      str[i] = str[i + n];
    }
  }
}

void insert_char(char *str, int pos, char chara) {
	int i;
  int len = strlen(str);
  if (pos <= len || pos >= 0) {
    for (i = len; i >= pos; i--) {
      str[i + 1] = str[i];
    }
    str[pos] = chara;
  }
}

void insert_str(char *str, int pos, char *chara){
	int i;
  int len = strlen(str);
  int len2 = strlen(chara);
  if (pos <= len || pos >= 0){
    for (i = len; i >= pos; i--){
      str[i + len2] = str[i];
    }
    for (i = 0; i < len2; i++){
      str[pos + i] = chara[i];
    }
  }
}

int find(char chara, char *str) {
	int itor;
  int inputlength = strlen(str);
  for (itor = 0; itor < inputlength; itor++) {
    if (str[itor] == chara) {
      return 1;
    }
  }
  return 0;
}

int count(char *str, char chara){
	int itor;
  int inputlength = strlen(str);
  int count = 0;
  for (itor = 0; itor < inputlength; itor++){
    if (str[itor] == chara){
      count++;
    }
  }
  return count;
}

int spot(char chara, char *str) {
	int itor;
  int inputlength = strlen(str);
  for (itor = 0; itor < inputlength; itor++) {
    if (str[itor] == chara) {
      return itor;
    }
  }
  return -1;
}

int inv_spot(char chara, char *str) {
	int itor;
  int inputlength = strlen(str);
  for (itor = inputlength; itor >=0 ; itor--) {
    if (str[itor] == chara) {
      return itor;
    }
  }
  return -1;
}

int n_spot(char chara, int n, char *str) {
	int itor;
	int m=0;
  int inputlength = strlen(str);
	if(n==0){
     return -1;	
	}else if(n>count(str,chara)){
	   return inputlength;
	}
  for (itor = 0; itor < inputlength; itor++) {
    if (str[itor] == chara) {
      m++;
    }
		if(m==n){
		 return itor;
		}
  }
  return -1;
}

int string2int(char *str) {
	int itor;
  int result = 0;
	int start = 0;
  int sign = 1; // show if the number is positive or negative
  int inputlength = strlen(str);
  if (str[0] == '~') {
    sign = -1;
    //getSubstring(str, 1, inputlength, str);
    start++;
  }
  for (itor = start; itor < inputlength; itor++) {
    if (str[itor] == '1') {
      result += 1;
    } else if (str[itor] == '2') {
      result += 2;
    } else if (str[itor] == '3') {
      result += 3;
    } else if (str[itor] == '4') {
      result += 4;
    } else if (str[itor] == '5') {
      result += 5;
    } else if (str[itor] == '6') {
      result += 6;
    } else if (str[itor] == '7') {
      result += 7;
    } else if (str[itor] == '8') {
      result += 8;
    } else if (str[itor] == '9') {
      result += 9;
    } else if (str[itor] == '0') {
      result += 0;
    }
    result = 10 * result;
  }
  result = sign * result / 10;
  return result;
}

float string2float(char str[]) {
	int itor;
	int start=0;
  float result = 0;
  int sign = 1; // show if the number is positive or negative
  int rec = 1;  // show if it is reciprocal
  int point = 0;
  int ret = 0; // show sum E notion
  int inputlength = strlen(str);
	
  if (str[0] == '`') {
    rec = -1;
    start++;
    //printf("str = %s\n", str);
    
  }
  if (str[0] == '~') {
    sign = -1;
    start++;
  }
  for (itor = start; itor < inputlength; itor++) {
    if (str[itor] == '1') {
      result += 1;
    } else if (str[itor] == '2') {
      result += 2;
    } else if (str[itor] == '3') {
      result += 3;
    } else if (str[itor] == '4') {
      result += 4;
    } else if (str[itor] == '5') {
      result += 5;
    } else if (str[itor] == '6') {
      result += 6;
    } else if (str[itor] == '7') {
      result += 7;
    } else if (str[itor] == '8') {
      result += 8;
    } else if (str[itor] == '9') {
      result += 9;
    } else if (str[itor] == '0') {
      result += 0;
    } else if (str[itor] == '.') {
      point = 1;
      result *= 0.1;
    } else if (str[itor] == 'E') {
      //char substr[(inputlength - itor)];
      getSubstring(str, (itor + 1), inputlength, str);
      ret += string2int(str);
      break;
    }
    result = 10 * result;
    ret = ret - point;
  }
  if (point == 0){
    result/=10;
  }
  result = pow(result * pow(10, ret) * sign, rec);  
  return result;
}

void neg_trans(const char *str, char *result) {
	int jtor;
  strcpy(result, str);
  int length = strlen(str);
  int num;  // position of "-"
  int num2;
  for (jtor=0; jtor<length; jtor++) { // convert all negatives like +(-1) and -(-2*(3+4))
                           // to +~1 and -~2*(3+4)
    if(result[jtor] == '(') {
      if (result[jtor+1] == '-') {
        /*for(int itor=jtor+2; itor<length; itor++){
          if(result[itor] == '('){
            bras++;
          }
          else if(result[itor] == ')'){
            bras--;
            if(bras==0){
              num2=itor;
              break;
            }
          }
        }*/
        //delete_chars(result, num2, 1);
        delete_chars(result, jtor+1, 1);
        insert_char(result, jtor+1, '~');
        //printf("clear case 0 = %s\n", result);
      }
    }
    else if(result[jtor]=='^'){
      if(result[jtor+1]=='-'){
        result[jtor+1]='~';
      }
    }
  }
  //printf("clear case 1 = %s\n", result);
  while (find('-', result)) {//convert all - to +negative
    num = spot('-', result);
    num2 = num + 1;
    if (result[num2] == '~') {
      delete_chars(result, num, 2);
      insert_char(result, num, '+');
    } 
    else {
      delete_chars(result, num, 1);
      insert_char(result, num, '~');
      insert_char(result, num, '+');//minus = add negative
    }
  }
  //printf("clear case 2 = %s\n", result);
}

void div_trans(char *result){
  while (find('/',result)){
    int num = spot('/',result);
    delete_chars(result, num, 1);
    insert_char(result, num, '`');
    insert_char(result, num, '*');
  }
}

void sign_transform(const char *str, char *result){
  neg_trans(str, result);
  div_trans(result);
}

char int2char(int integer){
    switch(integer){
        case 1: return '1'; break;
        case 2: return '2'; break;
        case 3: return '3'; break;
        case 4: return '4'; break;
        case 5: return '5'; break;
        case 6: return '6'; break;
        case 7: return '7'; break;
        case 8: return '8'; break;
        case 9: return '9'; break;
        default: return '0';
    }
}

void float2str(float input, char *str, int pre){
	int itor;
    char c;
    int nsign=0;
    int n=10;
    int rem;
    int ren;
    int frac;
    if (input<0){
        input=-input;
        nsign=1;
    }
    int inte=(int)trunc(input);
    //printf("integer part = %d\n", inte);
    input=(input-inte)*pow(10,pre+1);
    frac=(int)trunc(input);
    if(frac%10>5){
        frac=(int)trunc(frac/10)+1;
    }
    else if(frac%10<5){
        frac=(int)trunc(frac/10);
    }
    else if((frac-frac%10)%4!=0){
        frac=(int)trunc(frac/10)+1;
    }
    else{
        frac=(int)trunc(frac/10);
    }
    for ( itor=1; itor<=pre; itor++){
        n=pow(10,itor);
        rem=frac%n;
        ren=rem*10/n;
        frac-=rem;
        c=int2char(ren);
        insert_char(str, 0, c);
    }
    insert_char(str, 0, '.');
    int mag=1;
    for ( itor=9; itor>0; itor--){
        n=pow(10,itor);
        if(inte>=n){
            mag=itor;
            //printf("mag=%d\n",mag);
            break;
        }
    }
    for ( itor=1; itor<=mag; itor++){
        n=pow(10,itor);
        rem=inte%n;
        ren=rem/(n/10);
        inte-=rem;
        c=int2char(ren);
        insert_char(str, 0, c);
    }
    
        ren=inte/pow(10,mag);
        if(ren){
          c=int2char(ren);
          insert_char(str, 0, c);
        }
    if(nsign){
        insert_char(str, 0, '~');
    }
    //n=spot('.',str);
}

/*float first_order_sugercane_chopper(char *str){
	int itor;
  float result = 0;
  int knots_num = count(str, '+')+1;
  int num;
  char **termsarray = (char**)malloc(sizeof(char*)*knots_num);
  float *numsarray = (float*)malloc(sizeof(float)*knots_num);
  for (itor=0;itor<knots_num-1;itor++){//chop the sugercane
    num = spot('+',str);
    termsarray[itor]=(char *)malloc(sizeof(char*)*20);
    getSubstring(str, 0, num, termsarray[itor]);
    //printf("item = %s\n", termsarray[itor]);
    delete_chars(str, 0, num+1);
  }
  termsarray[knots_num-1]=(char *)malloc(sizeof(char*)*20);
  strcpy(termsarray[knots_num-1],str);
  //printf("item = %s\n", termsarray[knots_num-1]);
  for (itor=0;itor<knots_num;itor++){//eat the sugercane knots 
    if (find('*',termsarray[itor])){
      numsarray[itor]=second_order_sugercane_chopper(termsarray[itor]);
    }
    else if (find('^',termsarray[itor])){
      numsarray[itor]=third_order_sugercane_chopper(termsarray[itor]);
    }
    else{
      numsarray[itor]=string2float(termsarray[itor]);
    }
    //printf("term = %.8f\n",numsarray[itor]);
  }
  //printf("666\n");
  for (itor=0;itor<knots_num;itor++){
    result+=numsarray[itor];
    //free(termsarray[itor]);
  }
  //free(termsarray);
 // free(numsarray);
  return result;
}*/

float first_order_sugercane_chopper(char *str, char *knot1, char *knot2, char *knot3, char *std){
  int itor;
  int knots_num = count(str, '+')+1;
  volatile int pos;
	volatile int start;
	float fnot1;
	float fnot2;
	strcpy(knot1, std);
	
	
	pos=n_spot('+',1,str);
	getSubstring(str, 0, pos, knot1);
	if(find('*', knot1)){
	  fnot1=second_order_sugercane_chopper(knot1, knot2, knot3, std);
	}else if(find('^', knot1)){
    fnot1=third_order_sugercane_chopper(knot1, knot3, std);		
	}else{
	  fnot1=string2float(knot1);
	}
	start=pos;
	
	for(itor=1; itor<knots_num; itor++){
	  pos=n_spot('+',1+itor,str);
		getSubstring(str, start+1, pos, knot1);
		if(find('*', knot1)){
	    fnot2=second_order_sugercane_chopper(knot1, knot2, knot3, std);
	  }else if(find('^', knot1)){
      fnot2=third_order_sugercane_chopper(knot1, knot3, std);		
	  }else{
	    fnot2=string2float(knot1);
	  }
		fnot1=fnot1+fnot2;
	  start=pos;
	}		
	return fnot1;
}

float second_order_sugercane_chopper(char *str, char *knot2, char *knot3, char *std){
  int itor;
  int knots_num = count(str, '*')+1;
  volatile int pos;
	volatile int start;
	float fnot1;
	float fnot2;
	strcpy(knot2, std);
	
	pos=n_spot('*',1,str);
	getSubstring(str, 0, pos, knot2);
	if(find('^', knot2)){
	  fnot1=third_order_sugercane_chopper(knot2,knot3,std);
	}else{
	  fnot1=string2float(knot2);
	}
	start=pos;
	
	for(itor=1; itor<knots_num; itor++){
	  pos=n_spot('*',1+itor,str);
		getSubstring(str, start+1, pos, knot2);
		if(find('^', knot2)){
	    fnot2=third_order_sugercane_chopper(knot2,knot3,std);
	  }else{
	    fnot2=string2float(knot2);
	  }
		fnot1=fnot1*fnot2;
	  start=pos;
	}
		
	return fnot1;
}

float third_order_sugercane_chopper(char *str, char *knot3, char *std){//target, buffer, referrence
  int itor=1;	
	volatile int len=strlen(str);
  float result;
	strcpy(knot3, std);
	float fnot1;
	float fnot2;
	volatile int pos;
	//volatile int end;
  int knots_num = count(str, '^')+1;//ok
	  
	pos=n_spot('^',knots_num-1,str);
	getSubstring(str,pos+1,len,knot3);
	fnot1=string2float(knot3);
	strcpy(knot3,str);
	for (itor=1; itor<knots_num; itor++){
		len=pos;
	  pos=n_spot('^',knots_num-1-itor,knot3);
		getSubstring(knot3,pos+1,len,str);		
		fnot2=string2float(str);
		fnot1=powf(fnot2,fnot1);		
	}
	
	return fnot1;
}

void bracket_breaker(char *str, char *knot1, char *knot2, char *knot3, char *knot4, char *std){
    int itor;
    int length=strlen(str);
    float n;
    int pos1=0;
    int pos2=1;
	  strcpy(knot4, std);
    for(itor=0; itor<length; itor++){
        if(str[itor]=='('){
            pos1=itor;
        }
        else if(str[itor]==')'){
            pos2=itor;
            break;
        }
    }
		getSubstring(str, pos1+1, pos2, knot4);
		delete_chars(str, pos1, pos2-pos1+1);
		if(find('+',knot4)){
		  n=first_order_sugercane_chopper(knot4, knot1, knot2, knot3, std);
		}else if(find('*',knot4)){
		  n=second_order_sugercane_chopper(knot4, knot2, knot3, std);
		}else if(find('^',knot4)){
		  n=third_order_sugercane_chopper(knot4, knot3, std);
		}else{
		  n=string2float(knot4);
		}
		strcpy(knot4, std);
		float2str(n, knot4, 5);
		insert_str(str, pos1, knot4);
}

float bracket_calculator(char *str, char *buf, char *knot1, char *knot2, char *knot3, char *knot4, char *std){
    neg_trans(str, buf);
    div_trans(buf);
    while(find('(',buf)){
      bracket_breaker(buf, knot1, knot2, knot3, knot4, std);
    }
    float res;
    if(find('+',buf)){
		  res=first_order_sugercane_chopper(buf, knot1, knot2, knot3, std);
		}else if(find('*',buf)){
		  res=second_order_sugercane_chopper(buf, knot2, knot3, std);
		}else if(find('^',buf)){
		  res=third_order_sugercane_chopper(buf, knot3, std);
		}else{
		  res=string2float(buf);
		}
    return res;
}

