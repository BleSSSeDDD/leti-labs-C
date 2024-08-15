#include <iostream>
#include <pthread.h>
#include <unistd.h>
#include <locale.h>
#include <signal.h>
#include <cstring>
#include <netdb.h>
#include <arpa/inet.h>
#include <fcntl.h>

using namespace std;

int pipefd[2];

size_t strsize = 17;

void sig_handler(int signo){
    printf("\nget SIGINT; %d\n", signo);
    exit(0);
}

typedef struct{
    int flag;
} argstr;

void* proc1(void *argv){
    argstr *arg = (argstr *) argv;

    struct in_addr **addr;
    ssize_t rv;

    struct hostent *res = gethostbyname("www.discord.com");
    if(res == NULL) return NULL;
    char *buf;
    while(arg->flag){
        addr = (struct in_addr **)res->h_addr_list;

        const char *buf;
        buf = inet_ntoa(*addr[0]);

        strsize = sizeof(buf);
        rv = write(pipefd[1], &buf, strsize);
        if(rv == -1){
            perror("write");
        }
        sleep(1);
    }
    pthread_exit(NULL);
}

void* proc2(void *argv){
    argstr *arg = (argstr *) argv;

    ssize_t rv;
    const char *buf;

    while(arg->flag){
        sleep(1);
        buf = " ";
        rv = read(pipefd[0], &buf, strsize);
        if(rv == -1){
            perror("read");
        }
        if(rv == 0){
            perror("end of file");
            return NULL;
        }

        cout << buf << endl;
        fflush(stdout);
    }

    pthread_exit(NULL);
}

int main()
{
    signal(SIGINT, sig_handler);

    setlocale(LC_ALL, "rus");

    cout << "Программа начала работу" << endl;

    pthread_t id1, id2;

    int rv = pipe(pipefd);
	fcntl(pipefd[0], F_SETFL, O_NONBLOCK);
	fcntl(pipefd[1], F_SETFL, O_NONBLOCK);
	if (rv == -1) perror("-1");

    argstr argstr1;
    argstr1.flag = 1;

    argstr argstr2;
    argstr2.flag = 1;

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

    if(pthread_join(id2, NULL)){
        perror("Ошибка в pthread_join()");
        exit(3);
    }

    if(pthread_join(id1, NULL)){
        perror("Ошибка в pthread_join()");
        exit(4);
    }

    close(pipefd[0]);
    close(pipefd[1]);

    cout << "Программа завершила работу" << endl;

    return 0;
}

