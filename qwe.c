#include<stdio.h>
/*int main(){
    char str1[10];
    char str2[10];
    char str3[10];
    scanf("%s",str1);
    printf("\n%s",str1);
    //getchar();
    //gets(str2);
    fgets(str3,sizeof(str3),stdin);
    fputs(str3,stdout);
    return 0;
}
int main()
{
    int arr[]={10,20,30,40,50};
    int *ptr1=&arr[2];
    int *ptr2=&arr[4];
    //printf("value at ptr:%d\n",*ptr1);
    int diff=*ptr2-*ptr1;
    printf("value at ptr:%d\n",diff);
    return 0;
}*/
int main(){
    char *str="World";
    while(*str !='\0'){
        printf("%c",*str);
    }
    printf("%s\n",*str);
    return 0;
}
