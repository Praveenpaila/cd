#include<stdio.h>
#include<string.h>
#include<stdbool.h>
#include<stdlib.h>
#define size 10
bool isInt(char ch){
  if ((ch=='0'||ch=='1'||ch=='2'||ch=='3'||ch=='4'||ch=='5'||ch=='6'||ch=='7'||ch=='8'||ch=='9') )
    return true;
  return false;
}
bool isDelimeter(char ch){
  if (ch=='+'||ch=='-'||ch=='*'||ch=='/'||ch=='-'||ch==' '||ch=='='||ch=='<'||ch=='>'||ch=='('||ch==')'||ch=='{'||ch=='}')
    return true;
  return false;
}
bool isOperator(char ch){
  if (ch=='+'||ch=='-'||ch=='*'||ch=='/'||ch=='-'||ch=='='||ch=='<'||ch=='>')
    return true;
  return false;
}
bool isIdentifier(char* str){
  if (isInt(str[0]) || isDelimeter(str[0])  )
    return false;
    for(int i = 0; str[i] != '\0'; i++){
        if(!( (str[i]>='a' && str[i]<='z') ||
              (str[i]>='A' && str[i]<='Z') ||
              isInt(str[i]) ||
              str[i]=='_' ))
            return false;
    }
  return true;
}
bool isKeyWord(char*s){
  if (!strcmp(s,"if")||!strcmp(s,"else")||!strcmp(s,"for")||!strcmp(s,"while")||!strcmp(s,"do")||!strcmp(s,"int")||!strcmp(s,"float")||!strcmp(s,"long")||!strcmp(s,"char")||!strcmp(s,"return")||!strcmp(s,"switch")||!strcmp(s,"case")||!strcmp(s,"break")||!strcmp(s,"continue")||!strcmp(s,"void")||!strcmp(s,"struct")||!strcmp(s,"goto")||!strcmp(s,"static")||!strcmp(s,"double"))
    return true;
  return false;
}
bool isInteger(char*str){
  for (char i = 0; str[i] != '\0';i++){
    if (!isInt(str[i]) || (str[i]=='-' && i>0))
      return false;}
    return true;
  
}
bool isReal(char*str){
  bool hasDecimal = false;
  for (char i = 0; str[i] != '\0';i++){
    if((!isInt(str[i]) && str[i]!='.') ||(str[i]=='-' && i>0)  )
      return false;
    if (str[i]=='.')
      hasDecimal = true;
    }
      
    return hasDecimal;
  
}
char* subString(char*str,int left,int right){
  char *sub = (char *)malloc(sizeof(char) * (right - left + 2));
  int i = left;
  for (int i = left; i <=right;i++){
    sub[i - left] = str[i];
  }
  sub[right-left+1] = '\0';
  return sub;
}

void parseString(char*s){
  int left = 0, right = 0;
  int n = strlen(s);
  while(left<=n && right<=n){
    if (isDelimeter(s[right])==false)
      right++;
    if(isDelimeter(s[right]) && left==right){
      if(isOperator(s[right]))
        printf("\n%c is an operator\n", s[right]);
      right++;
       left = right;
    }
    else if((isDelimeter(s[right]) && left!=right) || (right==n && left!=right)){
      char *sub=subString(s,left,right-1);
      if (isKeyWord(sub)){
        printf("%s is a keyword\n", sub);
      }
      else if(isInteger(sub)){
        printf("%s is a isInteger\n", sub);
      }
      else if(isReal(sub)){
        printf("%s is a isReal\n", sub);
      }
      else if(isIdentifier(sub) && !isDelimeter(s[right-1])){
        printf("%s is a isIdentifier\n", sub);
      }
      else if(!isIdentifier(sub)&& !isDelimeter(s[right-1])  ){
        printf("%s is a not  isIdentifier\n", sub);
      }

      
      left = right;
    }
  }
}
int main(){
  char str[1000] = "int a = b + 1c";
  parseString(str);
}