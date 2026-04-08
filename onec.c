

#include<stdio.h>
#include<ctype.h>
#include<string.h>
int isvalididentifier(char str[]){
    if(!(isalpha(str[0])||str[0]=='_')){
        return 0;
    }
    for(int i=1;str[i]!='\0';i++){
        if(!(isalnum(str[i])||str[i]=='_'||str[i]=='['||str[i]==']'||str[i]=='('||str[i]==')'|| str[i]==' '))
            return 0;
    }
    return 1;
}
void classifyIdentifier(char str[]){
    if(!isvalididentifier(str)){
        printf("Invalid");
        return;
    }
    if(strcmp(str,"struct",7)==0){
        printf("Structure identifier");
    }
    else if(strchr(str,'[') &&strchr(str,']')){
        printf("Array Identifier");
    }
    else if(strchr(str,'(') && strchr(str,')')){
        printf("function identifier");
    }
    else{
        printf("Variable identifier");
    }
}
int main(){
    char input[100];
    printf("Enter Identifier");
    fgets(input,sizeof(input),stdin);
    input[strcspn(input,"\n")]=0;
    classifyidentifier(input);
    return 0;
}
