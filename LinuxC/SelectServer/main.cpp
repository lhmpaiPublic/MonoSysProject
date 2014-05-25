
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <sys/select.h>
#include <pthread.h>
#include <poll.h>
#include <netdb.h>
#include <sys/ioctl.h>
#include <netinet/in.h>
#include <net/if.h>

//buffer size
//버퍼 사이즈
#define BUF_SIZE 4096
//
#define BUF_32 32
//서버 생성 포트
#define SERVER_PORT 9100
//클라이언트 접속 포트 및 아이피
#define DLP_IP "192.168.20.77"
#define DLP_PORT 9000

//테스트를 위한 아이피 및 포
//#define DLP_IP "192.168.20.223"
//#define DLP_PORT 8550

//#define DLP_IP "192.168.20.201"
//#define DLP_PORT 8550

#include <iostream>
using namespace std;

int writeloop = true;
int str_len;
char buf[BUF_SIZE];
//mutex 동기화 구성 변수
pthread_mutex_t sync_mutex;
pthread_cond_t  sync_cond;

//DLP Client Socket
int sockfd=0;
//클라이언트 소켓 생성 함수
int ClinetSocket()
{
    struct sockaddr_in serv_addr;

	memset((char *)&serv_addr, 0x00, sizeof(serv_addr));


	serv_addr.sin_family=PF_INET;
	serv_addr.sin_addr.s_addr=inet_addr(DLP_IP);
	serv_addr.sin_port=htons(DLP_PORT);

	if((sockfd=socket(PF_INET, SOCK_STREAM, 0))<0)
	{
		printf("socket creation error\n");
		exit(1);
	}
        printf("socket created successfully. sockfd=%d\n", sockfd);

	if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr))<0)
	{
		printf("connect failed\n" );
		close(sockfd);
		exit(1);
	}
	return  sockfd;
}
//server 종료 체크를 위한 함수
int PollCloseCin()
{
    printf("server close ?? : enter \n");
    char bclose=false;
    int timeout = 500; // wait 100ms
    struct pollfd fd[1];
    fd[0].fd = fileno(stdin);
    fd[0].events = POLLIN;
    int ret = poll(fd, 1, timeout);
    if (ret == -1){
        printf("polling error \n");
    }
    else if((fd[0].revents & POLLIN) != 0)  {
      // got some data
      string command;
      getline(cin, command);
      printf("data : %s \n", command.c_str());
      bclose = true;
    } else {
      // check for error
      printf("polling temeout \n");
    }
    return bclose;
}
//server Select 소켓 구성
int SelectServer()
{
   int serv_sock, clnt_sock;
	struct sockaddr_in serv_addr, clnt_addr;
	struct timeval timeout;
	/*

struct timeval {

  long tv_sec;    // 초단위 정보

  long tv_usec;  // 마이크로 초 단위 정보

}

다음과 같이 timeval 구조체가 정의 되어 있고

select()함수의 마지막 매개변수로 쓰이고 있네요

select 함수는 관찰중인 파일 디스크립터에 변화가 생겨야 반환을 합니다.

때문에 변화가 없으면 무한정!!~~~~~~~~~~대기상태(블로킹)가 됩니다.

이러한 성질을 막기위해서 타임아웃을 정합니다.

이 변수 주소값을 select()함수의 마지막 인자로 전달해서

파일디스크립터값에 변화가 없으면 select함수는 0을 반환합니다.

타임아웃을 설정하기 싫다면!! NULL로 지정!!

*/

	fd_set reads, cpy_reads; // 파일디스크립터 보관용(원본, 사본)

	int fd_max; // select함수 리턴값 보관
	int fd_num;
	socklen_t addr_size;
	int i;

	serv_sock = socket(AF_INET, SOCK_STREAM, 0);
	memset(&serv_addr, 0, sizeof(serv_addr));
	serv_addr.sin_family = AF_INET;
	serv_addr.sin_port = htons(SERVER_PORT);
	serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    /*
	struct hostent *phostnet;
	char myaddr[BUF_32];
	memset(myaddr, 0, BUF_32);
	gethostname(myaddr, sizeof(myaddr));
	printf("hostname : %s\n", myaddr);
	phostnet = gethostbyname(myaddr);
    printf("port : %d\n",SERVER_PORT);
    for (int ndx = 0; NULL != phostnet->h_addr_list[ndx]; ndx++)
        printf( "server ip : %s\n", inet_ntoa( *(struct in_addr*)phostnet->h_addr_list[ndx]));
	*/
	//serv_addr.sin_addr.s_addr=inet_addr("192.168.20.204");
	struct ifreq ifr;
    /* I want to get an IPv4 IP address */
    ifr.ifr_addr.sa_family = AF_INET;
    /* I want IP address attached to "eth0" */
    strncpy(ifr.ifr_name, "eth0", IFNAMSIZ-1);
    ioctl(serv_sock, SIOCGIFADDR, &ifr);
    /* display result */
    printf("ip : %s\n", inet_ntoa(((struct sockaddr_in *)&ifr.ifr_addr)->sin_addr));
    printf("port : %d\n",SERVER_PORT);

	if(bind(serv_sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) == -1){
        perror("bind() error"); // 반환값이 -1이면 오류...
	}

	if(listen(serv_sock, 5) == -1){
        perror("listen() error");
	}

	FD_ZERO(&reads); // fd_set 변수인 reads를 모두 0으로 초기화
	FD_SET(serv_sock, &reads); // serv_sock 디스크립터 저장하여 reads로...
	fd_max = serv_sock; // max 값

	while(1)
	{
		cpy_reads = reads; // reads 값을 cpy_reads 에 복사
        timeout.tv_sec = 5;
		timeout.tv_usec = 500;

		if((fd_num = select(fd_max+1, &cpy_reads, 0, 0, &timeout)) == -1){
			printf("fd_num : %d\n", fd_num);
			perror("select() error"); // 반환값이 -1이면 오류...
			break;
		}

		if(fd_num == 0) // 반환값이 0이면 타임아웃에 의해서...
		{
            printf("continue\n");
            if(PollCloseCin()==true){
                writeloop=false;
                pthread_cond_signal(&sync_cond);
                 break;
            }
            continue;
         }


		for(i=0; i<fd_max+1; i++)
		{
			printf("i : %d\n", i);
			if(FD_ISSET(i, &cpy_reads)) // 검색결과가 변화가 있다면 양수반환
			{
				printf("fd_num : %d\n", fd_num);
				if(i == serv_sock) // 서버소켓이라면..
				{
					printf("putin serv_sock\n");
					addr_size = sizeof(clnt_addr);
					clnt_sock =
						accept(serv_sock, (struct sockaddr*)&clnt_addr, &addr_size);

                    if(clnt_sock == -1)
                        perror("accept() error!");
                    FD_SET(clnt_sock, &reads); // clnt_sock을 reads로 설정

					if(fd_max < clnt_sock){
                        fd_max = clnt_sock;
                        printf("fd_max change \n");
					}
					printf("connected client : %d \n", clnt_sock);
					printf("connect ip : %s, port : %d\n", inet_ntoa(clnt_addr.sin_addr), clnt_addr.sin_port);
				} // 연결됨을 확인
				else
				{
                    printf("read event \n");
                    pthread_mutex_lock(&sync_mutex);
					str_len = read(i, buf, BUF_SIZE);
					if(str_len == 0) // EOF일때는 종료한다
					{
						FD_CLR(i, &reads);
						close(i);
						printf("close client : %d \n", i);
					}
					else
					{
   						//write(i, buf, str_len);
   						pthread_cond_signal(&sync_cond);
   						if(sockfd){
                            write(sockfd, buf, str_len);
   						}
					}
					pthread_mutex_unlock(&sync_mutex);
					usleep(10);
				}
			}
		}
	}
	close(serv_sock);
	return 0;
}
//thread function
void *Serversocketthread(void *data){
        SelectServer();
        return NULL;
}
//hex code change
static char hexChar[] = {
	0x30 , 0x31 , 0x32 , 0x33 ,
	0x34 , 0x35 , 0x36 , 0x37 ,
	0x38 , 0x39 , 0x41 , 0x42 ,
	0x43 , 0x44 , 0x45 , 0x46
};
//byte to hex 바이트 문자를 헥사코드 변환출력 함수
void BytetoHexString(char* buf, int len)
{
    char xbuf[3];
    memset(xbuf, 0, sizeof(xbuf));
    for(int i=0; i<len; i++)
    {
        xbuf[0] = hexChar[(buf[i]&0xF0)>>4];
		xbuf[1] = hexChar[(buf[i]&0x0F)];
        printf("%s ", xbuf);
        if(i!=0 && (i%20)==0)
            printf("\n");
    }
    printf("\n");
}
int main()
{
    cout << "Hello world!" << endl;

    if(ClinetSocket()==0) return 0;
    pthread_t p_thread;
    int thr_id;
    int a = 100;

    pthread_mutex_init(&sync_mutex, NULL);
    pthread_cond_init(&sync_cond, NULL);

    printf("Before Thread\n");
    thr_id = pthread_create(&p_thread, NULL, Serversocketthread, (void *)&a);
    if (thr_id < 0)
    {
        perror("thread create error : ");
        exit(0);
    }
    // 식별번호 p_thread 를 가지는 쓰레드를 detach
    // 시켜준다.
    pthread_detach(p_thread);
    //서버 수신된 데이터를 출력하기 위한 구성 부분
    while(true){
        pthread_mutex_lock(&sync_mutex);
        pthread_cond_wait(&sync_cond, &sync_mutex);
        if(writeloop==false) break;
       printf("read data : size : %d \n", str_len);
       BytetoHexString(buf, str_len);
       pthread_mutex_unlock(&sync_mutex);
       usleep(10);
    }
    return 0;
}
