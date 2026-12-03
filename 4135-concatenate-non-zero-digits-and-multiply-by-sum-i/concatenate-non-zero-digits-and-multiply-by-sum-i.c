long long sumAndMultiply(int n) {
    long long num=0,sum=0;
    while(n!=0){
        int digit=n%10;
        if(digit>0){
            num=num*10+digit;
            sum+=digit;
        }
        n=n/10;
    }
    long long temp=num;
    num=0;
    while(temp>0){
        int digit=temp%10;
        num=num*10+digit;
        temp/=10;
    }
    return num*sum;
}