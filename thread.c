#include <pthread.h>
#include <stdio.h>
void* even(void*x){for(int i=2;i<20;i+=2)printf("%d ",i);return 0;}
void* odd(void*x){for(int i=1;i<20;i+=2)printf("%d ",i);return 0;}
int is_prime(int n){if(n<2)return 0;for(int i=2;i*i<=n;i++)if(n%i==0)return 0;return 1;}
void* prime(void*x){for(int i=2;i<20;i++)if(is_prime(i))printf("%d ",i);return 0;}
int main(){
    pthread_t t1,t2,t3;
    pthread_create(&t1,0,even,0);
    pthread_create(&t2,0,odd,0);
    pthread_create(&t3,0,prime,0);
    pthread_join(t1,0);pthread_join(t2,0);pthread_join(t3,0);
}


basic pthread#include <pthread.h>
#include <stdio.h>
void* work(void*x){printf("Hello from thread\n");return 0;}
int main(){
    pthread_t t;
    pthread_create(&t,0,work,0);
    pthread_join(t,0);
}