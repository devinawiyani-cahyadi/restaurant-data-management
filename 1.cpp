#include<stdio.h>
#include<string.h>

int main(){
    char stringA[120],stringB[120];
    scanf("%s",stringA);getchar();
    scanf("%s",stringB);getchar();

    int lenA=strlen(stringA);
    int lenB=strlen(stringB);

    int idx=0;
    while(idx<lenA && idx<lenB && stringA[idx]==stringB[idx]){
        idx++;
    }

    char awalan[120];
    for(int i=0; i<idx; i++){
        awalan[i]=stringA[i];
    }
    awalan[idx]='\0';

    int count=0;
    while(count<lenA && count<lenB && stringA[lenA-1-count]==stringB[lenB-1-count]){
        count++;
    }

    char akhiran[120];
    for(int i=0;i<count;i++){
        akhiran[i]=stringA[lenA-count+i];
    }
    akhiran[count]='\0';

    if(idx>0 && count>0){
        char hasil[240];
        int indexHasil=0;
        for(int i=0; i<idx; i++){
            hasil[indexHasil++]=awalan[i];
        }
        for(int i=0;i<count;i++){
            hasil[indexHasil++]=akhiran[i];
        }
        hasil[indexHasil]='\0';

        int lenHasil=strlen(hasil);
        for(int i=0;i<lenHasil;i++){
            if(hasil[i]>='A' && hasil[i]<='Z'){
                hasil[i]+=32;
            }else if(hasil[i]>='a' && hasil[i]<='z'){
                hasil[i]-=32;
            }
        }

        printf("%s\n",hasil);
    }else{
        printf("No Output\n");
    }

    return 0;
}




