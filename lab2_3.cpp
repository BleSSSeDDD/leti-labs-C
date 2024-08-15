#include <iostream>
#include <pthread.h>
#include <unistd.h>
#include <locale.h>
#include <signal.h>
#include <string.h>

using namespace std;

pthread_mutex_t mut;

struct timespec tp;

void sig_handler(int signo)
{
printf("\nget SIGINT; %d\n", signo);
exit(0);
}

typedef struct{
    char c;
    char flag;
} argstr;

void* proc1(void *argv){
    argstr *arg = (argstr *) argv;
    while(arg->flag){
        while ( 1 ) {
            clock_gettime(CLOCK_REALTIME, &tp);
            tp.tv_sec+=2;
            int rv = pthread_mutex_timedlock(&mut, &tp);
            if (rv == 0) {
                break;
            }
            else{
                cout<< strerror(rv) << endl;
            }
        }
        for(int i = 0; i < 5; ++i){
            cout << arg->c << endl;
            sleep(1);
        }
        pthread_mutex_unlock(&mut);
        sleep(1);
    }
    pthread_exit(NULL);
}

void* proc2(void *argv){
    argstr *arg = (argstr *) argv;
    while(arg->flag){
        while ( 1 ) {
            clock_gettime(CLOCK_REALTIME, &tp);
            tp.tv_sec+=2;
            int rv = pthread_mutex_timedlock(&mut, &tp);
            if (rv == 0) {
                break;
            }
            else{
                cout<< strerror(rv) << endl;
            }
        }
        for(int i = 0; i < 5; ++i){
            cout << arg->c << endl;
            sleep(1);
        }
        pthread_mutex_unlock(&mut);
        sleep(1);
    }
    pthread_exit(NULL);
}

int main()
{
    signal(SIGINT, sig_handler);

    setlocale(LC_ALL, "rus");

    cout << "Программа начала работу" << endl;

    pthread_t id1, id2;

    argstr argstr1;
    argstr1.flag = 1;
    argstr1.c = '1';

    argstr argstr2;
    argstr2.flag = 1;
    argstr2.c = '2';

    if(pthread_create(&id1, NULL, proc1, &argstr1)){
        perror("Ошибка в pthread_create()");
        exit(1);
    }

    if(pthread_create(&id2, NULL, proc2, &argstr2)){
        perror("Ошибка в pthread_create()");
        exit(2);
    }

    cout<< "Программа ожидает нажатия клавиши:" << endl;

    getchar();

    argstr1.flag = 0;
    argstr2.flag = 0;


    if(pthread_join(id1, NULL)){
        perror("Ошибка в pthread_join()");
        exit(3);
    }

    if(pthread_join(id2, NULL)){
        perror("Ошибка в pthread_join()");
        exit(4);
    }

    cout << "Программа завершила работу" << endl;

    return 0;
}
