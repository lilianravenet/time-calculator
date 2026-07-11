#include <unistd.h>
int daysPerMonth[12]={31,28,31,30,31,30,31,31,30,31,30,31};
void print(const char* str){
    int len=0;
    while (*(str+len)!='\0')len++;
    write(1,str,len);
}
void println(const char* str) {
    print(str);
    print("\n");
}
void displayHelp() {
    println("C++ TIME CALCULATOR");
    println("flags:");
    println("-b or --begin    start time");
    println("-e or --end      stop time");
    println("-h or --help     display this help");
    println("");
    println("24h format:      DD/MM/YYYY HH:MM:SS");
    println("Example usage:   ./main -b \"9/3/2012 11:06:04\" -e \"26/6/2026 17:14:03\"");
}
char* intToStr(int value){
    char* str = new char[16];
    int i=0;
    do{
        *(str+i++)=(value%10)+'0';
        value/=10;
    }while(value>0);
    int final=i;
    *(str+i)='\0';
    char* strReverse = new char[16];
    for(int j=0;j<final;j++)*(strReverse+j)=*(str+(final-1-j));
    *(strReverse+final)='\0';
    delete[]str;
    return(strReverse);
}
int strToInt(const char* str){
    int result=0;
    for(int i=0;*(str+i)!='\0';i++){
        result*=10;
        result+=*(str+i)-'0';
    }
    return(result);
}
int strCompare(const char* str1, const char* str2){
    int i=0;
    while(*(str1+i)==*(str2+i)){
        if(*(str1+i)=='\0')return(0);
        i++;
    }
    return(*(str1+i)-*(str2+i));
}
int strLen(const char* str){
    int i=0;
    while(*(str+i)!='\0')i++;
    return(i);
}
char* strCopy(const char* str){
    int size=strLen(str);
    char* copy=new char[size++];
    int i=0;
    while(i<size){
        *(copy+i)=*(str+i);
        i++;
    }
    *(copy+i)='\0';
    return(copy);
}
bool isDigit(const char c){
    return(c>='0'&&c<='9');
}
void appendStr(char* str,const char* modif){
    int modifLen=strLen(modif);
    for(int i=0;i<16;i++){
        if(*(str+i)=='\0'){
            int j;
            for(j=0;j<modifLen;j++)*(str+i+j)=*(modif+j);
            *(str+i+j)='\0';
            break;
        }
    }
}
int* organizeDateTime(int* array) {
    int bucket=*array;
    *array=*(array+2);
    *(array+2)=bucket;
    return(array);
}
int* parseValue(const char* time){
    int* values=new int[3];
    int position=0;
    int currentValue=0;
    bool isReadingDigit=false;
    for(int i=0;*(time+i)!='\0';i++){
        if(isDigit(*(time+i))){
            currentValue*=10;
            currentValue+=*(time+i)-'0';
            isReadingDigit=true;
        }else if(isReadingDigit){
            *(values+position++)=currentValue;
            currentValue=0;
            isReadingDigit=false;
        }
    }
    *(values+position)=currentValue;
    return(values);
}
int digitSum(const char* str){
    int sum=0;
    for(int i=0;*(str+i);++i){
        if(isDigit(*(str+i))){
            char* digit=new char[2];
            *digit=*(str+i);
            *(digit+1)='\0';
            sum+=strToInt(digit);
        }
    }
    return(sum);
}
bool isNull(const char* date, const char* time){
    return(digitSum(date)+digitSum(time)==0);
}
bool isLeapYear(int y){
    return((y%4==0&&y%100!=0)||(y%400==0));
}
bool midnightCross(const int start[], const int stop[]){
    return(*(start+3)*3600+*(start+4)*60+*(start+5)>*(stop+3)*3600+*(stop+4)*60+*(stop+5));
}
int getDaysInMonth(int month,int year){
    if(month==2)return(isLeapYear(year)?29:28);
    return(*(daysPerMonth+(month-1)));
}
int daysSinceYearZero(const int date[]){
    int year=*date;
    int month=*(date+1);
    int day=*(date+2);
    int totalDays=0;
    for(int y=0;y<year;y++){
        if(isLeapYear(y)){
            totalDays+=366;
        }else{
            totalDays+=365;
        }
    }
    for(int m=1;m<month;m++)totalDays+=getDaysInMonth(m,year);
    totalDays+=day;
    return(totalDays);
}
char* calcTime(const int arrStart[],const int arrStop[]){
    int totalSecsStart=*(arrStart+3)*3600+*(arrStart+4)*60+*(arrStart+5);
    int totalSecsStop=*(arrStop+3)*3600+*(arrStop+4)*60+*(arrStop+5);
    if(midnightCross(arrStart,arrStop))totalSecsStop+=(24*3600);
    int diff=totalSecsStop-totalSecsStart;
    int resultHour=diff/3600;
    int resultMinute=(diff%3600)/60;
    int resultSec=diff%60;
    int results[]={resultHour,resultMinute,resultSec};
    char*formOutput=new char[16];
    *formOutput='\0';
    for(int i=0;i<3;i++){
        if(*(results+i)<10)appendStr(formOutput,"0");
        appendStr(formOutput,intToStr(*(results+i)));
        if(i<=1)appendStr(formOutput,":");
    }
    return(formOutput);
}
char* calcDate(const int arrStart[],const int arrStop[]){
    int diff=daysSinceYearZero(arrStop)-daysSinceYearZero(arrStart);
    if(midnightCross(arrStart,arrStop))diff--;
    int resultWeek=diff/7;
    int resultDay=diff%7;
    char* weekStr=intToStr(resultWeek);
    char* dayStr=intToStr(resultDay);
    int numOfDigits;
    if(resultWeek!=0){
        numOfDigits=strLen(weekStr)+strLen(dayStr);
    }else{
        numOfDigits=strLen(dayStr);
    }
    char*formOutput=new char[numOfDigits+4];
    formOutput[0]='\0';
    if(resultWeek!=0){
        appendStr(formOutput,weekStr);
        appendStr(formOutput,"w ");
    }
    appendStr(formOutput,dayStr);
    appendStr(formOutput,"d");
    delete[]weekStr;
    delete[]dayStr;
    return(formOutput);
}
int main(int argc,char*argv[]){
    char*startTime=new char[16/2];
    char*stopTime=new char[16/2];
    for(int i=0;i<argc;i++){
        int j;
        if(strCompare(*(argv+i),"-b")==0||strCompare(*(argv+i),"--begin")==0){
            char* argvArg=*(argv+i+1);
            for(j=0;*(argvArg+j)!='\0';j++)*(startTime+j)=*(argvArg+j);
            *(startTime+j)='\0';
        }else if(strCompare(*(argv+i),"-e")==0||strCompare(*(argv+i),"--end")==0){
            char* argvArg=*(argv+i+1);
            for(j=0;*(argvArg+j)!='\0';j++)*(stopTime+j)=*(argvArg+j);
            *(stopTime+j)='\0';
        }else if(strCompare(*(argv+i),"-h")==0||strCompare(*(argv+i),"--help")==0){
            displayHelp();
        }
    }
    int* startArr=organizeDateTime(parseValue(startTime));
    int* stopArr=organizeDateTime(parseValue(stopTime));
    char* resultDate=calcDate(startArr,stopArr);
    char* resultTime=calcTime(startArr,stopArr);
    char* result=new char[strLen(resultDate)+strLen(resultTime)+1];
    result[0]='\0';
    if(!isNull(resultDate,resultTime)){        
        appendStr(result,resultDate);
        appendStr(result," ");
        appendStr(result,resultTime);
    }else{
        appendStr(result,"Null");
    }
    print("Time diff: ");
    println(result);
    delete[]result;
    return(0);
}