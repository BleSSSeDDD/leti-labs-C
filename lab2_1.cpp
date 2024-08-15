#include <iostream>
#include <pthread.h>
#include <unistd.h>
#include <locale.h>

using namespace std;

typedef struct{
    char c;
    char flag;
} argstr;

void* proc1(void *argv){
    argstr *arg = (argstr *) argv;

    while(arg->flag){
        for(int i = 0; i < 5; ++i){
            cout << arg->c << endl;
            sleep(1);
        }
        sleep(1);
    }

    int res = 1;
    int *ptr =(int*) malloc(sizeof(int));
    if (ptr == NULL){
        cout << "Ошибка выделения памяти" << endl;
        res = -1;
    }
    *ptr = res;
    pthread_exit(ptr);
}

void* proc2(void *argv){
    argstr *arg = (argstr *) argv;

    while(arg->flag){
        for(int i = 0; i < 5; ++i){
            cout << arg->c << endl;
            sleep(1);
        }
        sleep(1);
    }

    int res = 1;
    int *ptr =(int*) malloc(sizeof(int));
    if (ptr == NULL){
        cout << "Ошибка выделения памяти" << endl;
        res = -1;
    }
    *ptr = res;
    pthread_exit(ptr);
}

int main()
{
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

    cout << "Программа ожидает нажатия клавиши" << endl;

    getchar();

    argstr1.flag = 0;
    argstr2.flag = 0;

    void *ptr1 = malloc(sizeof(int));
    if(ptr1 == NULL){
        cout << "Ошибка выделения памяти" << endl;
        return 1;
    };

    void *ptr2 = malloc(sizeof(int));
    if(ptr2 == NULL){
        cout << "Ошибка выделения памяти" << endl;
        return 1;
    };

    if(pthread_join(id1, &ptr1)){
        perror("Ошибка в pthread_join()");
        exit(3);
    }
    int ret = *(int*)ptr1;
    if(ret == -1){
        return 1;
    }
    free(ptr1);
    cout << "Код возврата из 1 потока: "<< ret << endl;

    if(pthread_join(id2, &ptr2)){
        perror("Ошибка в pthread_join()");
        exit(4);
    }
    ret = *(int*)ptr2;
    if(ret == -1){
        return 1;
    }
    free(ptr2);
    cout << "Код возврата из 2 потока: "<< ret << endl;

    cout << "Программа завершила работу" << endl;

    return 0;
}
