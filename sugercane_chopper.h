
//calculation method of ^, *, and +
float third_order_sugercane_chopper(char *str, char *knot1, char *std);
float second_order_sugercane_chopper(char *str, char *knot2, char *knot3, char *std);
float first_order_sugercane_chopper(char *str, char *knot1, char *knot2, char *knot3, char *std);

//get substring *result from *str
void getSubstring(const char *str, int start, int end,  char *result);

//basic string processor
void delete_chars(char *str, int pos, int n);
void insert_char(char *str, int pos, char chara);
void insert_str(char *str, int pos, char *chara);
int find(char chara, char *str);//return yes or no
int spot(char chara, char *str);//return first target character position
int inv_spot(char chara, char *str);//return last target character position
int n_spot(char chara, int n, char *str);//return nth target character position
int count(char *str, char chara);//return number of a certain character 

//transfer between numbers and strings
int string2int(char *str);
float string2float(char str[]);
char int2char(int m);
void float2str(float input, char *str, int pre);//automatically round up the last digit, but only save with at least precision of 2

//transform of the input formula so it can be processed by the sugercane_choppers
void neg_trans(const char *str, char *result);//transfer - to +negative
void div_trans(char *result);//transfer / to *reciprocal
void sign_transform(const char *str, char *result);//contains previous two functions
void bracket_breaker(char *str, char *knot1, char *knot2, char *knot3, char *knot4, char *std);

//a sum-up function that uses functions above to calculate correct user-input string formula into float number
float bracket_calculator(char *str, char *buf, char *knot1, char *knot2, char *knot3, char *knot4, char *std);
