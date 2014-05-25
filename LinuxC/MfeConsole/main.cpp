

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostream>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#include <errno.h>

using namespace std;


//#define DLP_IP "192.168.20.77"
//#define DLP_PORT 9000

//#define DLP_IP "192.168.20.223"
//#define DLP_PORT 8550

#define DLP_IP "192.168.20.202"
#define DLP_PORT 9100


int ClinetSocket();
int testdata(int sockfd);
int send_statusmsg(int sockfd);
//클라이언트 소켓 아이디
int sockfd;

int main()
{
    cout << "Hello world!" << endl;
   ClinetSocket();
    bool loop=true;
    while(loop)
    {
        char ch = getchar();
        switch(ch)
        {
            case 'q':
            case 'Q': loop=false;
                break;
                case '1':
                {
                    send_statusmsg(sockfd);
                }break;
        }
    }
    close (sockfd);
    return 0;
}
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
		printf("connect failed, errno=%d(%s)\n", errno, strerror(errno) );
		exit(1);
	}
	return  sockfd;
}

int send_statusmsg(int sockfd)
{
	int res;
	char msgbuf[10240];

	int targetCount;

	targetCount = 7;

	// Send Header "DLP"
	memset (msgbuf, 0x00, sizeof(msgbuf));
	sprintf (msgbuf,"DLP%c", 0x01);
	res=write(sockfd, msgbuf, strlen(msgbuf));

	memset (msgbuf, 0x00, sizeof(msgbuf));

	//sprintf (msgbuf+strlen(msgbuf), "IDENT123RECV_UNIT1SEND_UNIT10000");
	sprintf (msgbuf+strlen(msgbuf), "12345678RECV_UNIT1SEND_UNIT10000");
/*
	sprintf (msgbuf+8+strlen(msgbuf), "RECV_UNIT1SEND_UNIT10000");
	sprintf (msgbuf+0, "%c", 0x01);
*/
/*
					 12345678901234567890123456789012
*/

	//short int datasizenum = 2000;
	short int datasizenum;

	datasizenum = 1+(107*targetCount);

	unsigned char datasizebuf[8];

	// data size
	// 30,31
	memcpy (datasizebuf+1, (char*)&datasizenum, 1);
	memcpy (datasizebuf, ((char*)&datasizenum)+1, 1);
	memcpy (msgbuf+30, datasizebuf, 2);


	// Msg Type = 4 : RASIT
	msgbuf[28] = 4;

	// Channel No
	msgbuf[29] = 'A';

	res=write(sockfd, msgbuf, 32);


    sleep(1);
////

	int writepos=0;
	memset (msgbuf, 0x00, sizeof(msgbuf));


	writepos=0;

// -----------------------------------------------------------------------------------------------------
	sprintf (msgbuf, "X");
// -----------------------------------------------------------------------------------------------------



	int basepos;

// -----------------------------------------------------------------------------------------------------
	basepos = 1;
// -----------------------------------------------------------------------------------------------------

	// Target No
	writepos=0;
	sprintf (msgbuf+basepos+writepos, "T1111");

	// Date
	writepos=5;
	sprintf (msgbuf+basepos+writepos, "1311251122");

	// Target Coordinate
	writepos=15;
	sprintf (msgbuf+basepos+writepos, "11AAA1111122222");

	// Range
	writepos=30;
	sprintf (msgbuf+basepos+writepos, "1000");

	// Direction
	writepos=34;
	sprintf (msgbuf+basepos+writepos, "좌측방향");

	// TargetChr
	writepos=42;
	sprintf (msgbuf+basepos+writepos, "가가가가");

	// Target Scale
	writepos=50;
	sprintf (msgbuf+basepos+writepos, "100가");

	// Station
	writepos=55;
	sprintf (msgbuf+basepos+writepos, "WW0001200023");

	// Target en
	writepos=67;
	sprintf (msgbuf+basepos+writepos, "REMARK7890123456789012345678901234567890");


// -----------------------------------------------------------------------------------------------------
	basepos=1+107;
// -----------------------------------------------------------------------------------------------------

	// Target No
	writepos=0;
	sprintf (msgbuf+basepos+writepos, "T2222");

	// Date
	writepos=5;
	sprintf (msgbuf+basepos+writepos, "1311251123");

	// Target Coordinate
	writepos=15;
	sprintf (msgbuf+basepos+writepos, "22AAA3333344444");

	// Range
	writepos=30;
	sprintf (msgbuf+basepos+writepos, "2000");

	// Direction
	writepos=34;
	sprintf (msgbuf+basepos+writepos, "좌측방향");

	// TargetChr
	writepos=42;
	sprintf (msgbuf+basepos+writepos, "가가가가");

	// Target Scale
	writepos=50;
	sprintf (msgbuf+basepos+writepos, "100가");

	// Station
	writepos=55;
	sprintf (msgbuf+basepos+writepos, "WW0008800099");

	// Target en
	writepos=67;
	sprintf (msgbuf+basepos+writepos, "REMARK7890123456789012345678901234567890");


// -----------------------------------------------------------------------------------------------------
	basepos=1+107+107;
// -----------------------------------------------------------------------------------------------------

	// Target No
	writepos=0;
	sprintf (msgbuf+basepos+writepos, "T3333");

	// Date
	writepos=5;
	sprintf (msgbuf+basepos+writepos, "1311251123");

	// Target Coordinate
	writepos=15;
	sprintf (msgbuf+basepos+writepos, "33AAA55555666666");

	// Range
	writepos=30;
	sprintf (msgbuf+basepos+writepos, "3000");

	// Direction
	writepos=34;
	sprintf (msgbuf+basepos+writepos, "좌측방향");

	// TargetChr
	writepos=42;
	sprintf (msgbuf+basepos+writepos, "가가가가");

	// Target Scale
	writepos=50;
	sprintf (msgbuf+basepos+writepos, "100가");

	// Station
	writepos=55;
	sprintf (msgbuf+basepos+writepos, "WW0008800099");

	// Target en
	writepos=67;
	sprintf (msgbuf+basepos+writepos, "REMARK7890123456789012345678901234567890");


// -----------------------------------------------------------------------------------------------------
	basepos=1+107+107+107;
// -----------------------------------------------------------------------------------------------------

	// Target No
	writepos=0;
	sprintf (msgbuf+basepos+writepos, "T3333");

	// Date
	writepos=5;
	sprintf (msgbuf+basepos+writepos, "1311251123");

	// Target Coordinate
	writepos=15;
	sprintf (msgbuf+basepos+writepos, "33AAA55555666666");

	// Range
	writepos=30;
	sprintf (msgbuf+basepos+writepos, "3000");

	// Direction
	writepos=34;
	sprintf (msgbuf+basepos+writepos, "좌측방향");

	// TargetChr
	writepos=42;
	sprintf (msgbuf+basepos+writepos, "가가가가");

	// Target Scale
	writepos=50;
	sprintf (msgbuf+basepos+writepos, "100가");

	// Station
	writepos=55;
	sprintf (msgbuf+basepos+writepos, "WW0008800099");

	// Target en
	writepos=67;
	sprintf (msgbuf+basepos+writepos, "REMARK7890123456789012345678901234567890");

	// -----------------------------------------------------------------------------------------------------
	basepos=1+107+107+107+107;
// -----------------------------------------------------------------------------------------------------

	// Target No
	writepos=0;
	sprintf (msgbuf+basepos+writepos, "T3333");

	// Date
	writepos=5;
	sprintf (msgbuf+basepos+writepos, "1311251123");

	// Target Coordinate
	writepos=15;
	sprintf (msgbuf+basepos+writepos, "33AAA55555666666");

	// Range
	writepos=30;
	sprintf (msgbuf+basepos+writepos, "3000");

	// Direction
	writepos=34;
	sprintf (msgbuf+basepos+writepos, "좌측방향");

	// TargetChr
	writepos=42;
	sprintf (msgbuf+basepos+writepos, "가가가가");

	// Target Scale
	writepos=50;
	sprintf (msgbuf+basepos+writepos, "100가");

	// Station
	writepos=55;
	sprintf (msgbuf+basepos+writepos, "WW0008800099");

	// Target en
	writepos=67;
	sprintf (msgbuf+basepos+writepos, "REMARK7890123456789012345678901234567890");

	// -----------------------------------------------------------------------------------------------------
	basepos=1+107+107+107+107+107;
// -----------------------------------------------------------------------------------------------------

	// Target No
	writepos=0;
	sprintf (msgbuf+basepos+writepos, "T3333");

	// Date
	writepos=5;
	sprintf (msgbuf+basepos+writepos, "1311251123");

	// Target Coordinate
	writepos=15;
	sprintf (msgbuf+basepos+writepos, "33AAA55555666666");

	// Range
	writepos=30;
	sprintf (msgbuf+basepos+writepos, "3000");

	// Direction
	writepos=34;
	sprintf (msgbuf+basepos+writepos, "좌측방향");

	// TargetChr
	writepos=42;
	sprintf (msgbuf+basepos+writepos, "가가가가");

	// Target Scale
	writepos=50;
	sprintf (msgbuf+basepos+writepos, "100가");

	// Station
	writepos=55;
	sprintf (msgbuf+basepos+writepos, "WW0008800099");

	// Target en
	writepos=67;
	sprintf (msgbuf+basepos+writepos, "REMARK7890123456789012345678901234567890");

	// -----------------------------------------------------------------------------------------------------
	basepos=1+107+107+107+107+107+107;
// -----------------------------------------------------------------------------------------------------

	// Target No
	writepos=0;
	sprintf (msgbuf+basepos+writepos, "T3333");

	// Date
	writepos=5;
	sprintf (msgbuf+basepos+writepos, "1311251123");

	// Target Coordinate
	writepos=15;
	sprintf (msgbuf+basepos+writepos, "33AAA55555666666");

	// Range
	writepos=30;
	sprintf (msgbuf+basepos+writepos, "3000");

	// Direction
	writepos=34;
	sprintf (msgbuf+basepos+writepos, "좌측방향");

	// TargetChr
	writepos=42;
	sprintf (msgbuf+basepos+writepos, "가가가가");

	// Target Scale
	writepos=50;
	sprintf (msgbuf+basepos+writepos, "100가");

	// Station
	writepos=55;
	sprintf (msgbuf+basepos+writepos, "WW0008800099");

	// Target en
	writepos=67;
	sprintf (msgbuf+basepos+writepos, "REMARK7890123456789012345678901234567890");



	int msgLength;
	msgLength = 1+(107*targetCount);

	sprintf (msgbuf+(msgLength), "%c", 0xfe);

	// Send Data
	res=write(sockfd, msgbuf, msgLength+1);
	printf ("write length = %d result=%d \n", msgLength, res);

    return 0;
}
