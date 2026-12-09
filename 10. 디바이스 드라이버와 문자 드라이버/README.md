# 디바이스 드라이버와 문자 드라이버

*임베디드 리눅스 커널 학습 문서*

디바이스 파일에서 드라이버 함수까지: 연결 고리와 제작 3단계

| 항목 | 내용 |
|---|---|
| 대상 독자 | 임베디드 리눅스 커널을 처음 공부하는 입문자 |
| 실습 보드 | Raspberry Pi (64비트 Raspberry Pi OS, 커널 6.6 계열) |
| 실습 예제 | [EX10-01] 난수 읽기, [EX10-03]~[EX10-05] 문자 디바이스 등록과 함수 구현, [EX10-08] 버퍼 드라이버 |
| 선수 지식 | C 언어, 커널 모듈 기초(모듈 파라미터), VFS 객체(inode·file) |
| 기술 기준 시점 | 2026년 12월 (Linux 6.x 커널 기준) |

---

## 이 문서 보는 법

이 문서는 강의 자료를 바탕으로, 입문자가 혼자서도 문자 디바이스 드라이버를 이해하고 직접 만들 수 있도록 원리와 순서를 풀어 쓴 학습 문서다. 장은 강의 순서를 그대로 따른다. 3장에서 디바이스 파일과 드라이버를 잇는 "연결 지도"를 그리고, 4~6장의 제작 3단계가 각각 지도의 어느 고리를 채우는지 장마다 다시 짚는다. 연결 관계는 콜센터 비유 하나로 끝까지 설명한다.

### 박스 범례

| 모양 | 이름표 | 쓰임 |
|---|---|---|
| 실선 + 회색 배경 | [핵심] [주의] [명령어/공식] | 꼭 기억할 원리, 최신 기준으로 바로잡은 내용이나 실수하기 쉬운 점, 외워 둘 명령어 |
| 점선 + 흰 배경 | [보충] [질문 답변] [요청 반영] | 이해를 돕기 위해 덧붙인 내용, 학습 중 나온 질문에 대한 답과 설명 요청에 대한 추가 설명 |

> Markdown 판에서는 두 종류의 박스를 모두 인용 블록(`>`)으로 표시하고, 맨 앞의 이름표로 구분한다.

[보충] 박스와 표시가 붙은 내용은 원본 강의 자료에 없던 것을 이해를 돕기 위해 더한 것이다. 조건이나 예외가 많은 개념은 ① 무엇인가 ② 왜 그런가 ③ 언제 주의하나 순서로 설명하고, ③은 [상황 | 이유 | 비유] 표로 정리했다.

### 코드와 그림

- 코드와 명령은 코드 블록에 넣었다. 제목이 "코드:"이면 작성할 소스, "실습 결과:"이면 명령을 실행한 화면이다. 줄 끝의 `/* … */`, `# …`는 이해를 돕기 위해 단 주석이다.
- `$`로 시작하는 줄은 사용자가 입력하는 명령이고, 나머지는 출력이다. `[ 1750.536258 ]` 같은 시간 값은 실행할 때마다 다르다.
- 그림은 흑백 인쇄에 맞춰 회색 명암과 실선·점선으로 구분했다. 굵은 테두리는 중요한 대상, 점선은 사라지거나 선택적인 대상을 뜻한다.

### 장↔원본 대응표

| 장 | 주요 내용 | 원본 슬라이드 |
|---|---|---|
| 1장 디바이스 드라이버의 종류 | 문자·블록·네트워크 드라이버, 기본 구조 비교 | 1~2 |
| 2장 디바이스 파일 | /dev, mknod, Major·Minor 번호, [EX10-01] | 3~5 |
| 3장 디바이스 파일과 드라이버를 잇는 연결 고리 | 디바이스 파일의 역할, inode의 i_rdev, dev_t, 연결 지도와 제작 3단계 | 6~8 |
| 4장 제작 1단계: 디바이스 번호 등록 | register_chrdev_region, alloc_chrdev_region | 9 |
| 5장 제작 2단계: cdev 객체 만들고 추가하기 | cdev 구조체, cdev 등록 API, [EX10-03], [EX10-04] | 10~14 |
| 6장 제작 3단계: file_operations 함수 구현 | open 호출 과정, file·file_operations, open/release/read/write/ioctl, ioctl 번호, 세 단계 정리 | 15~25 |
| 7장 실습: 버퍼 드라이버 구현 | [EX10-08] 요구 사항, 구현 코드, 동작 확인, Minor별 동작 | 26~30 |
| 부록 | A 명령어·함수, B 반영 위치·정정 목록, C 용어 사전 | — |

---

## 목차

- 1장 디바이스 드라이버의 종류
  - 1.1 세 가지 드라이버
  - 1.2 세 드라이버의 기본 구조
- 2장 디바이스 파일
  - 2.1 /dev 디렉터리와 디바이스 파일의 특징
  - 2.2 mknod 명령
  - 2.3 Major 번호와 Minor 번호
  - 2.4 디바이스 파일 사용: [EX10-01] 난수 얻기
- 3장 디바이스 파일과 드라이버를 잇는 연결 고리
  - 3.1 디바이스 파일의 역할
  - 3.2 디바이스 번호를 담는 inode 구조체
  - 3.3 디바이스 번호 (dev_t)
  - 3.4 드라이버 제작 3단계와 연결 지도
- 4장 제작 1단계: 디바이스 번호 등록
  - 4.1 디바이스 번호 등록 및 해제 함수
- 5장 제작 2단계: cdev 객체 만들고 추가하기
  - 5.1 cdev 구조체
  - 5.2 문자 디바이스 등록 API
  - 5.3 [EX10-03] cdev 동적 할당 후 문자 디바이스 등록
  - 5.4 [EX10-04] 전통적인 문자 디바이스 등록
- 6장 제작 3단계: file_operations 함수 구현
  - 6.1 xxx_open이 호출되는 과정
  - 6.2 열린 디바이스 파일을 표현하는 file 구조체
  - 6.3 file_operations 구조체
  - 6.4 xxx_open과 xxx_release
  - 6.5 xxx_read
  - 6.6 xxx_write
  - 6.7 xxx_ioctl
  - 6.8 ioctl 번호
  - 6.9 세 단계 정리: 연결 지도의 완성
- 7장 실습: 버퍼 드라이버 구현
  - 7.1 [EX10-08] 요구 사항
  - 7.2 요구 사항과 연결 지도의 대응
  - 7.3 구현 코드
  - 7.4 실행과 동작 확인
  - 7.5 Minor 번호별로 다르게 동작시키기
- 부록 A 핵심 명령어·커널 함수 모음
- 부록 B 원본 질문·요청 반영 위치표와 표기 정정 목록
- 부록 C 용어 사전

---

## 1장 디바이스 드라이버의 종류

**디바이스 드라이버**(device driver)는 하드웨어 장치를 제어하는 커널 코드다. 응용 프로그램은 하드웨어를 직접 만질 수 없으므로, 시스템 콜로 커널에 부탁하고 커널은 그 장치의 드라이버에게 일을 맡긴다. 리눅스의 디바이스 드라이버는 다루는 장치의 성격에 따라 세 종류뿐이다.

### 1.1 세 가지 드라이버

| 종류 | 제어하는 장치 | 응용 프로그램이 쓰는 시스템 콜 | 커널 상위 계층이 다루는 단위 |
|---|---|---|---|
| **문자 디바이스 드라이버** (Character device driver) | GPIO, 시리얼(UART), 타이머 등. 대부분의 장치가 여기에 속함 | open, close, read, write, ioctl | 바이트(문자) |
| **블록 디바이스 드라이버** (Block device driver) | HDD, SD 카드 등 저장 장치. 반드시 파일시스템과 함께 쓰임 | open, close, read, write | 블록 |
| **네트워크 인터페이스 드라이버** (Network interface driver) | 이더넷, 무선랜 등 네트워크 장치 | socket, read, write, recvfrom, sendto | 패킷 |

문자 디바이스는 데이터를 **바이트 단위의 흐름**으로 주고받는 장치다. 키보드에서 글자가 하나씩 들어오듯 순서대로 읽고 쓴다. 블록 디바이스는 정해진 크기의 **블록**(예: 512바이트, 4KB) 단위로, 원하는 위치를 골라 읽고 쓰는 장치다. **패킷**(packet)은 네트워크로 보내기 위해 데이터를 일정한 크기로 나누고, 받는 곳·보내는 곳 주소 같은 정보(헤더)를 붙인 묶음이다. 택배에 비유하면 물건(데이터)을 상자에 나눠 담고 송장(헤더)을 붙인 것이다.

### 1.2 세 드라이버의 기본 구조

세 드라이버는 "응용 프로그램 → 커널 상위 계층 → 드라이버 → 하드웨어"라는 기본 흐름은 같다. 차이는 **커널 상위 계층이 얼마나 많은 일을 대신해 주느냐**에 있다.

![[그림 1] 세 종류 디바이스 드라이버의 기본 구조와 계층별 데이터 단위](images/fig01.png)

*[그림 1] 세 종류 디바이스 드라이버의 기본 구조와 계층별 데이터 단위*

- **문자 디바이스**: 응용 프로그램이 `/dev/gpio` 같은 디바이스 파일에 `read()`/`write()`를 하면, 커널 상위 계층은 거의 하는 일 없이 바이트를 그대로 드라이버에 넘긴다. 데이터를 어떻게 해석하고 장치를 어떻게 움직일지는 드라이버가 직접 정한다.
- **블록 디바이스**: 응용 프로그램이 보통 파일(`/etc/issue`)을 읽으면 파일시스템이 "몇 번 블록"으로 바꾸고, 블록 계층이 요청을 모으고 순서를 정한 뒤 드라이버에 넘긴다. 유저 공간에서는 두 가지로 접근할 수 있다. 파일시스템을 거쳐 보통 파일로 접근하거나, `/dev/mmcblk0p1` 같은 블록 디바이스 파일을 직접 `open()`해 `read()`/`ioctl()`로 접근한다(포맷 도구, 파티션 도구가 이렇게 한다).
- **네트워크 디바이스**: 응용 프로그램이 `socket()`으로 만든 소켓에 `send()`(write)/`recv()`(read)를 하면, 네트워크 스택(TCP/IP)이 데이터를 패킷으로 나누고 헤더를 붙여 드라이버에 넘긴다. 네트워크 장치에는 `/dev` 아래의 디바이스 파일이 없고, `eth0`, `wlan0` 같은 인터페이스 이름으로 다룬다.

> **[요청 반영] 세 드라이버를 한 그림에 놓고 비교하기**
>
> 위 기본 구조 그림의 가운데 열(커널 상위 계층)을 보면 차이가 한눈에 보인다.
>
> | 항목 | 문자 | 블록 | 네트워크 |
> |---|---|---|---|
> | 응용 프로그램이 여는 것 | 디바이스 파일 (/dev/gpio) | 보통 파일 또는 블록 디바이스 파일 | 소켓 |
> | 커널 상위 계층 | 거의 없음 | 파일시스템 + 블록 계층 | 네트워크 스택(TCP/IP) |
> | 상위 계층 → 드라이버 단위 | 바이트 | 블록 | 패킷 |
> | 드라이버가 맡는 일 | 데이터 해석과 장치 제어 전부 | 블록을 장치에 읽고 쓰기 | 패킷을 장치로 보내고 받기 |

> **[질문 답변] 블록 디바이스와 네트워크 디바이스는 "커널에 대부분 존재한다"는 것이 무슨 뜻인가?**
>
> 드라이버가 해야 할 복잡한 일 대부분을 **커널의 상위 계층이 이미 갖추고 있다**는 뜻이다. 블록 디바이스는 파일시스템(ext4, FAT32)과 블록 계층이 파일을 블록으로 바꾸고, 요청을 모으고, 캐시하고, 순서를 정한다. 네트워크 디바이스는 네트워크 스택이 TCP/IP 처리, 재전송, 라우팅을 모두 한다. 그래서 이 두 드라이버는 "이 블록을 장치에 써라", "이 패킷을 보내라"처럼 정해진 형식의 단순한 일을 반복한다.
>
> 반면 문자 디바이스는 상위 계층이 거의 없어서, 들어온 바이트의 의미를 정하고 장치를 어떻게 움직일지 **드라이버가 스스로 설계**해야 한다. 비유하면 블록·네트워크 드라이버는 공장 라인(커널)이 다 정해 준 공정을 맡는 작업자이고, 문자 드라이버는 주문을 직접 해석해 물건을 만드는 공방 주인이다. 이 문서의 나머지가 문자 디바이스 드라이버를 다루는 것도, 직접 만들 일이 가장 많은 종류이기 때문이다.

---

## 2장 디바이스 파일

응용 프로그램이 디바이스 드라이버에 접근하려면 어떻게 해야 할까? 리눅스는 장치를 **파일처럼** 다루게 한다. 디바이스 파일에 데이터를 읽거나 쓰면, 그 디바이스 파일에 연결된 디바이스 드라이버가 동작한다.

### 2.1 /dev 디렉터리와 디바이스 파일의 특징

디바이스 파일은 `/dev` 디렉터리에 모여 있다.

**실습 결과: /dev 디렉터리 보기**

```console
$ ls /dev
autofs   loop6   snd          tty43   vcsa2
block    loop7   spidev10.0   tty44   vcsa3
...
```

디바이스 파일은 일반 파일과 특성이 다르다. `ls -l`로 일반 파일과 비교해 보자.

**실습 결과: 일반 파일과 디바이스 파일 비교**

```console
$ ls -l /etc/issue
-rw-r--r-- 1 root root   27 Oct 31  2024 /etc/issue
$ ls -l /dev/urandom
crw-rw-rw- 1 root root 1, 9 Oct 26 11:36 /dev/urandom
```

![[그림 2] ls -l 출력에서 일반 파일과 디바이스 파일의 차이](images/fig02.png)

*[그림 2] ls -l 출력에서 일반 파일과 디바이스 파일의 차이*

> **[질문 답변] 디바이스 파일은 일반 파일과 무엇이 다른가?**
>
> | 항목 | 일반 파일 (/etc/issue) | 디바이스 파일 (/dev/urandom) |
> |---|---|---|
> | 첫 글자(파일 종류) | `-` (일반 파일) | `c` (문자 디바이스) 또는 `b` (블록 디바이스) |
> | 크기 자리 | 파일 크기 27바이트 | `1, 9` — Major 번호와 Minor 번호 |
> | 디스크에 저장된 내용 | 실제 데이터 27바이트 | 없음. 이름과 번호(inode)만 있음 |
> | read()를 하면 | 디스크의 데이터를 읽음 | 번호에 연결된 드라이버의 read 함수가 실행됨 |
>
> 즉 디바이스 파일은 데이터를 담는 그릇이 아니라, **"어느 드라이버에게 연결할지"를 적어 둔 번호표**다.

### 2.2 mknod 명령

디바이스 파일에는 **파일 종류, Major 번호, Minor 번호**가 들어 있다. 디바이스 파일은 `mknod` 명령으로 만든다. 형식은 `mknod 파일이름 종류(c 또는 b) Major Minor`다.

**실습 결과: mknod로 디바이스 파일 만들기**

```console
$ sudo mknod /dev/mycdev c 125 0     # 문자 디바이스, Major 125, Minor 0
$ ls -l /dev/mycdev
crw-r--r-- 1 root root 125, 0 Oct 28 17:09 /dev/mycdev
$ sudo mknod /dev/mybdev b 126 0     # 블록 디바이스, Major 126, Minor 0
$ ls -l /dev/mybdev
brw-r--r-- 1 root root 126, 0 Oct 28 17:10 /dev/mybdev
$ cat /dev/mycdev                    # 만든 파일을 읽어 보면?
cat: /dev/mycdev: No such device or address
```

> **[질문 답변] 만든 디바이스 파일을 읽으면 왜 에러가 나는가?**
>
> `mknod`는 "125:0번에 연결하라"는 **번호표만 만들 뿐**, 그 번호를 맡을 드라이버를 만들지는 않는다. `cat`이 `/dev/mycdev`를 열면 커널은 125:0번을 등록한 문자 디바이스 드라이버를 찾는데, 아무도 등록하지 않았으므로 `ENXIO`(No such device or address) 오류를 돌려준다. 전화번호부에 번호를 적어 두었지만 아직 개통되지 않은 번호로 전화를 건 것과 같다. 이 번호를 맡을 드라이버를 만들어 등록하는 방법이 4~6장의 내용이다.

### 2.3 Major 번호와 Minor 번호

**Major 번호**는 디바이스 드라이버의 고유 번호다. 디바이스 드라이버는 자신만의 Major 번호를 가지며, Major 번호가 같은 디바이스 드라이버는 없다. 단, 문자 드라이버와 블록 드라이버는 번호표가 따로라서 같은 Major 번호를 쓸 수 있다(예: 문자 1번은 메모리 장치, 블록 1번은 RAM 디스크).

**Minor 번호**는 디바이스 드라이버가 제어하는 장치 번호다. 각 Major 번호는 여러 개의 Minor 번호를 가질 수 있다. Major 번호가 같아도 Minor 번호가 다르면 디바이스 드라이버는 다른 동작을 한다. 예를 들어 블록 디바이스 `/dev/ram0`과 `/dev/ram1`은 Major 번호가 모두 1번이지만 Minor 번호는 각각 0과 1이고 서로 다른 RAM 디스크를 다룬다.

![[그림 3] Major 번호 하나의 드라이버가 Minor 번호마다 다른 장치를 다루는 모습](images/fig03.png)

*[그림 3] Major 번호 하나의 드라이버가 Minor 번호마다 다른 장치를 다루는 모습*

> **[핵심] Major = 대표번호, Minor = 내선번호**
>
> 회사 대표번호(Major)로 전화하면 그 회사(드라이버)로 연결되고, 내선번호(Minor)에 따라 영업팀, 총무팀(장치)으로 나뉜다. 같은 회사라도 부서마다 하는 일이 다르듯, 같은 드라이버라도 Minor 번호마다 다르게 동작할 수 있다.

Major 번호와 Minor 번호는 거의 대부분 이미 정해져 있다. 커널 소스의 `Documentation/admin-guide/devices.txt` 파일에 목록이 있다.

**코드: Documentation/admin-guide/devices.txt (일부)**

```text
  1 char    Memory devices
              3 = /dev/null       Null device
              5 = /dev/zero       Null byte source
              8 = /dev/random     Nondeterministic random number gen.
              9 = /dev/urandom    Faster, less secure random number gen.
  1 block   RAM disk
              0 = /dev/ram0       First RAM disk
...
120-127 char    LOCAL/EXPERIMENTAL USE       # 실험용으로 비워 둔 번호
120-127 block   LOCAL/EXPERIMENTAL USE
```

정해진 Major 번호가 없는 경우에는 동적으로 할당받거나 비어 있는 번호를 사용한다. 120~127번은 개인 실험용으로 비워 둔 번호라서, 이 문서의 실습은 Major 120을 쓴다. 지금 커널에 등록된 Major 번호는 `cat /proc/devices`로 볼 수 있다.

### 2.4 디바이스 파일 사용: [EX10-01] 난수 얻기

디바이스 파일은 일반 파일과 똑같이 `open()`, `read()`, `close()`로 쓴다. 다음은 `/dev/urandom`(Major 1, Minor 9)에서 난수 4바이트를 읽는 프로그램이다.

**코드: randtest.c**

```c
#define MAX_RAND_NUM 4

int main(void)
{
    int i, fd;
    char key[MAX_RAND_NUM];

    fd = open("/dev/urandom", O_RDONLY);        /* 디바이스 파일 열기 */
    if (fd == -1) return EXIT_FAILURE;
    if (read(fd, key, MAX_RAND_NUM) == -1)      /* 드라이버가 난수 4바이트를 채움 */
        return EXIT_FAILURE;
    close(fd);

    for (i = 0; i < MAX_RAND_NUM; i++)
        printf("%02X\n", key[i]);               /* 16진수 두 자리로 출력 */
    return EXIT_SUCCESS;
}
```

**실습 결과: 난수 프로그램 실행**

```console
$ ./randtest
A6
83
81
D6
```

프로그램은 파일을 읽었을 뿐이지만, 실제로는 `/dev/urandom`의 번호 1:9를 맡은 메모리 장치 드라이버의 read 함수가 실행되어 난수를 만들어 `key`에 채웠다. 응용 프로그램 입장에서는 **장치든 파일이든 똑같이 다룰 수 있다**는 것이 디바이스 파일의 장점이다.

> **[주의] char는 아키텍처마다 부호가 다르다**
>
> `printf("%02X", key[i])`에서 `key`가 `char`이면, 0x80 이상인 값(위 결과의 83, 81)은 아키텍처에 따라 다르게 찍힌다. ARM(라즈베리 파이)의 `char`는 부호 없는 형이라 `83`으로 나오지만, x86 PC의 `char`는 부호 있는 형이라 음수로 바뀌어 `FFFFFF83`이 출력된다. 바이트 데이터를 다룰 때는 `unsigned char key[MAX_RAND_NUM];`처럼 부호 없는 형을 쓰면 어디서나 같은 결과가 나온다.

---

## 3장 디바이스 파일과 드라이버를 잇는 연결 고리

2장에서 디바이스 파일은 번호표이고, 그 번호를 맡을 드라이버가 따로 있어야 한다는 것을 보았다. 이 장에서는 **응용 프로그램 → 디바이스 파일 → 드라이버 함수**로 이어지는 연결이 어떤 고리들로 이루어져 있는지 전체 지도를 그린다. 4~6장의 드라이버 제작 3단계는 모두 이 지도의 고리를 하나씩 채우는 일이다.

### 3.1 디바이스 파일의 역할

디바이스 파일은 응용 프로그램과 디바이스 드라이버 사이의 **매개체** 역할을 한다. 응용 프로그램은 디바이스 파일의 **이름**으로 접근하고, 커널은 디바이스 파일의 **Major·Minor 번호**에 해당하는 디바이스 드라이버를 동작시킨다.

![[그림 4] 응용 프로그램의 시스템 콜이 디바이스 파일을 거쳐 드라이버 함수로 연결되는 모습](images/fig04.png)

*[그림 4] 응용 프로그램의 시스템 콜이 디바이스 파일을 거쳐 드라이버 함수로 연결되는 모습*

> **[요청 반영] 디바이스 파일을 거쳐 드라이버 함수가 호출되는 흐름**
>
> 위 그림은 디바이스 파일을 만들고 드라이버를 등록한 뒤에 일어나는 일이다.
>
> 1. **이름으로 접근**: 응용 프로그램은 `open("/dev/mydev")`처럼 디바이스 파일의 이름만 안다. 드라이버가 누구인지, 번호가 몇인지는 모른다.
> 2. **번호 확인**: 커널은 `/dev/mydev`에 적힌 번호 120:0을 읽는다.
> 3. **드라이버 함수 호출**: 120:0을 등록한 드라이버의 함수표(`file_operations`)에서 시스템 콜에 맞는 칸(open→`.open`, close→`.release`, read→`.read`, write→`.write`, ioctl→`.unlocked_ioctl`)을 찾아, 그 칸에 연결된 드라이버 함수(`xxx_open()` 등)를 호출한다.
>
> `close()`가 `.release`로, `ioctl()`이 `.unlocked_ioctl`로 이름이 바뀌는 점에 주의하자(6.3절).

이 구조에서 두 쪽이 서로를 확인하는 방법이 다르다는 점이 중요하다. **응용 프로그램은 디바이스 파일의 이름을 보고, 디바이스 드라이버는 Major·Minor 번호를 보고** 자기 담당인지 확인한다. 그래서 둘을 이어 주는 공통 언어는 번호다.

또 하나 알아 둘 점은, **디바이스 드라이버는 디바이스 파일이 없어도 아무 문제 없이 로딩되고 동작한다**는 것이다. 다만 디바이스 파일이 없으면 응용 프로그램이 드라이버에 접근할 길이 없을 뿐이다. 반대로 2.2절처럼 디바이스 파일만 있고 드라이버가 없으면, 접근은 시도할 수 있지만 받을 상대가 없어 오류가 난다. 둘 다 있어야 연결이 완성된다.

> **[핵심] 콜센터 비유로 보는 전체 구조**
>
> 이 문서는 디바이스 파일과 드라이버의 관계를 콜센터에 비유해 끝까지 설명한다.
>
> | 실제 | 콜센터 비유 |
> |---|---|
> | 응용 프로그램 | 전화를 거는 고객 |
> | 디바이스 파일 (/dev/mydev) | 고객 휴대전화의 연락처 항목 "우리 고객센터" (이름 + 번호) |
> | 디바이스 번호 120:0 | 전화번호 (대표번호 120, 내선 0) |
> | 드라이버의 번호 등록 (4장) | 전화번호 개통 |
> | cdev 등록 (5장) | 개통한 번호를 교환기의 실제 회선에 연결 |
> | file_operations와 xxx_ 함수 (6장) | 상담 매뉴얼(문의 종류별 담당)과 상담원 |
>
> 고객은 연락처의 이름만 누르고, 교환기는 번호로 회선을 찾는다. 연락처가 없으면 고객이 전화를 못 걸 뿐 콜센터는 멀쩡하고, 번호가 개통되지 않았으면 "없는 번호입니다"(ENXIO)가 나온다.

### 3.2 디바이스 번호를 담는 inode 구조체

디바이스 파일에 적힌 번호는 어디에 저장될까? `mknod`로 디바이스 파일을 만들면 파일시스템에 그 파일의 **inode**가 생기고, 번호는 inode에 기록된다. 커널이 그 파일을 다룰 때는 메모리에 inode 객체를 만들며, 사용되는 파일마다 inode 객체가 하나씩 생성된다.

**코드: inode 구조체의 디바이스 관련 필드 (linux/fs.h, 일부)**

```c
struct inode {
    dev_t i_rdev;                       /* 이 디바이스 파일의 디바이스 번호 */
    ...
    union {
        struct block_device *i_bdev;    /* 블록 디바이스일 때만 유효 */
        struct cdev         *i_cdev;    /* 문자 디바이스일 때만 유효 */
    };
    ...
};
```

| 필드 | 의미 |
|---|---|
| `i_rdev` | inode가 표현하는 디바이스 파일의 디바이스 번호. `iminor()`, `imajor()` 함수로 Minor 번호와 Major 번호를 알 수 있다 |
| `i_bdev` | 블록 디바이스를 표현하는 구조체 포인터. 블록 디바이스인 경우에만 유효 |
| `i_cdev` | 문자 디바이스를 표현하는 구조체(cdev, 5장) 포인터. 문자 디바이스인 경우에만 유효. 처음 open할 때 커널이 채운다 |

**코드: iminor()와 imajor() (linux/fs.h)**

```c
static inline unsigned iminor(const struct inode *inode)
{
    return MINOR(inode->i_rdev);    /* i_rdev에서 Minor 번호만 꺼냄 */
}

static inline unsigned imajor(const struct inode *inode)
{
    return MAJOR(inode->i_rdev);    /* i_rdev에서 Major 번호만 꺼냄 */
}
```

![[그림 5] mknod로 만든 디바이스 파일의 번호가 inode의 i_rdev에 저장되는 모습](images/fig05.png)

*[그림 5] mknod로 만든 디바이스 파일의 번호가 inode의 i_rdev에 저장되는 모습*

> **[질문 답변] 왜 디바이스 번호를 inode에 저장하는가?**
>
> 디바이스 파일에는 데이터가 없으므로, 번호를 둘 곳은 파일의 정보 카드인 inode뿐이다(일반 파일의 크기·블록 위치가 들어갈 자리를 디바이스 파일은 번호 저장에 쓴다). 그리고 커널은 파일을 열 때 경로를 따라가 결국 inode에 도착하므로, inode에 번호가 있으면 **열자마자 번호를 바로 알 수 있다**. 커널은 `inode->i_rdev`로 담당 드라이버를 찾고(6.1절), 드라이버는 `iminor(inode)`로 "몇 번 장치를 열었는지" 알아낸다(6.4절, 7장).
>
> [보충] 단, `i_cdev`는 mknod 때가 아니라 그 파일을 **처음 open할 때** 커널이 찾아서 채운다. 그 전까지는 비어 있다.

> **[질문 답변] 디바이스 파일 하나에 inode는 왜 하나만 생성되는가?**
>
> inode는 **파일 자체**를 나타내는 객체이기 때문이다. 파일시스템 안에서 파일 하나는 inode 번호 하나로 구별되고, 커널은 메모리의 inode 객체를 inode 캐시에 보관하며 "이 파일시스템의 몇 번 inode"로 찾는다. 그래서 여러 프로그램이 같은 디바이스 파일을 여러 번 열어도, 커널은 캐시에서 이미 있는 inode 객체를 찾아 함께 쓴다. 새로 만드는 것은 열 때마다 생기는 file 객체(6.2절)뿐이다.
>
> 하나만 두는 이유는 inode에 담긴 정보가 **누가 열든 같기** 때문이다. 디바이스 번호(i_rdev), 권한, 소유자, 처음 open 때 찾아 둔 cdev(i_cdev)는 모두 파일 하나에 하나뿐인 정보다. 열 때마다 inode를 따로 만들면 같은 정보를 여러 벌 들고 있게 되어 메모리를 낭비하고, 한쪽에서 권한을 바꿨을 때 다른 쪽이 옛 값을 보는 불일치가 생긴다. 반대로 읽은 위치(f_pos)처럼 여는 사람마다 달라야 하는 정보는 file 객체에 따로 둔다.
>
> | 객체 | 몇 개 생기나 | 담는 정보 | 예: /dev/mydev를 두 프로그램이 열면 |
> |---|---|---|---|
> | inode | 파일마다 1개 | 누구에게나 같은 정보 (i_rdev, 권한, i_cdev) | 1개를 함께 씀 |
> | file | 열 때마다 1개 | 여는 사람마다 다른 정보 (f_pos, f_flags, private_data) | 2개 |
>
> [보충] "하나"의 기준은 디바이스 번호가 아니라 **파일**이다. mknod로 같은 번호 120:0인 파일을 `/dev/mydev`와 `/dev/mydev_b` 두 개 만들면 inode도 두 개이고, 둘 다 `i_rdev = 120:0`이라 같은 드라이버로 연결된다. 하드 링크(`ln`)로 만든 이름은 같은 inode를 가리키므로 inode가 하나다. 또 최근 배포판의 `/dev`는 디스크가 아니라 메모리 위의 파일시스템(devtmpfs)이지만, 파일마다 inode 하나라는 원리는 같다.

### 3.3 디바이스 번호 (dev_t)

디바이스 번호는 Major 번호와 Minor 번호를 결합한 번호로, `dev_t` 타입으로 표현한다. `dev_t` 타입은 결국 `unsigned int`(32비트)이고, **상위 12비트에 Major 번호, 하위 20비트에 Minor 번호**가 들어간다. 그래서 Major는 0~4095, Minor는 0~1,048,575까지 쓸 수 있다.

![[그림 6] dev_t의 비트 구성과 매크로의 계산 방법](images/fig06.png)

*[그림 6] dev_t의 비트 구성과 매크로의 계산 방법*

| 매크로 | 하는 일 |
|---|---|
| `MAJOR(dev)` | dev_t 타입인 dev에서 Major 번호만 추출 |
| `MINOR(dev)` | dev_t 타입인 dev에서 Minor 번호만 추출 |
| `MKDEV(ma, mi)` | Major 번호 ma와 Minor 번호 mi를 결합한 디바이스 번호를 생성 |

**코드: 매크로 사용 예**

```c
unsigned int device_major = 120;
unsigned int device_minor_start = 0;
dev_t devt;

devt = MKDEV(device_major, device_minor_start);   /* 120:0 → 0x07800000 */
device_major = MAJOR(devt);                       /* 다시 120 */
```

이 `dev_t`가 연결의 공통 언어다. 디바이스 파일 쪽에서는 inode의 `i_rdev`에, 드라이버 쪽에서는 등록한 번호(4장)와 cdev의 `dev`(5장)에 같은 형식으로 저장되므로, 커널은 두 값을 그대로 비교해 짝을 찾는다.

### 3.4 드라이버 제작 3단계와 연결 지도

이제 전체 지도를 그릴 수 있다. 연결 고리는 **디바이스 파일 쪽**과 **드라이버 쪽** 두 줄로 나뉜다.

![[그림 7] 디바이스 파일 쪽과 드라이버 쪽의 연결 지도](images/fig07.png)

*[그림 7] 디바이스 파일 쪽과 드라이버 쪽의 연결 지도*

디바이스 파일 쪽(위 줄)은 `mknod` 한 번으로 만들어진다. 응용 프로그램 → 디바이스 파일 → inode(`i_rdev = 120:0`)까지다. 드라이버 쪽(아래 줄)은 드라이버가 insmod될 때 직접 등록해야 하는 고리들이며, 이것을 만드는 것이 **디바이스 드라이버 제작의 3단계**다. 그리고 응용 프로그램이 `open()`을 하는 순간, 커널이 위 줄의 `i_rdev`와 아래 줄의 번호를 비교해 두 줄을 잇는다(점선).

| 제작 단계 | 채우는 고리 | 핵심 함수 | 콜센터 비유 | 이 단계를 빠뜨리면 | 본문 |
|---|---|---|---|---|---|
| ① 디바이스 번호 등록 | 드라이버가 맡을 번호 범위(120:0~120:3) | `register_chrdev_region()`, `alloc_chrdev_region()` | 전화번호 개통 | 다른 드라이버와 번호가 겹칠 수 있음 | 4장 |
| ② cdev 객체 만들고 추가 | 번호 ↔ file_operations를 잇는 cdev | `cdev_init()`/`cdev_alloc()`, `cdev_add()` | 회선 연결 | open 시 ENXIO (No such device or address) | 5장 |
| ③ file_operations 함수 구현 | 시스템 콜마다 실행될 실제 함수 | `xxx_open()`, `xxx_read()` 등 | 상담원 배치 | 그 시스템 콜이 기본 동작만 함(예: read는 EINVAL) | 6장 |

> **[핵심] 앞으로 읽는 방법**
>
> 4·5·6장은 각 장의 첫머리에 이 지도를 다시 보여 주고, 그 장에서 채우는 고리를 굵은 테두리와 회색으로 표시한다. 장을 읽으며 "지금 만드는 것이 지도의 어느 고리인가"를 확인하면, 따로따로 보이던 함수들이 하나의 연결로 이어진다.

---

## 4장 제작 1단계: 디바이스 번호 등록

디바이스 드라이버 제작의 첫 번째 과정은 이 드라이버가 맡을 **디바이스 번호를 커널에 등록**하는 것이다. 연결 지도에서 드라이버 쪽 줄의 첫 고리다.

![[그림 8] 연결 지도에서 1단계가 채우는 고리: 디바이스 번호](images/fig08.png)

*[그림 8] 연결 지도에서 1단계가 채우는 고리: 디바이스 번호*

### 4.1 디바이스 번호 등록 및 해제 함수

| 함수 | 하는 일 |
|---|---|
| `int register_chrdev_region(dev_t from, unsigned count, const char *name);` | 등록 방법 1: **고정된 Major 번호**와 고정된 Minor 번호의 범위를 등록. `from`은 Major 번호와 Minor 시작 번호, `count`는 Minor 번호의 개수, `name`은 /proc/devices에 나오는 이름. 실패 시 음수 리턴 |
| `int alloc_chrdev_region(dev_t *dev, unsigned baseminor, unsigned count, const char *name);` | 등록 방법 2: **Major 번호는 자동으로 할당**받고 Minor 번호는 고정된 범위를 등록. `baseminor`는 Minor 시작 번호, `count`는 Minor 번호의 개수. 자동으로 할당받은 Major 번호와 baseminor를 결합하여 `dev`가 가리키는 곳에 저장. 실패 시 음수 리턴 |
| `void unregister_chrdev_region(dev_t from, unsigned count);` | 디바이스 번호 반납. `from`은 Major 번호와 Minor 시작 번호, `count`는 Minor 번호의 개수 |

등록은 보통 모듈의 시작 함수(insmod 때 실행)에서, 반납은 종료 함수(rmmod 때 실행)에서 한다. 등록한 범위와 똑같은 `from`, `count`로 반납해야 한다.

**코드: 디바이스 번호 등록과 반납 (devtest.c 일부)**

```c
#define DEVICE_MAJOR 120
static int device_minor_count = 4;
static dev_t devt;

static int __init devtest_init(void)
{
    devt = MKDEV(DEVICE_MAJOR, 0);                       /* 120:0부터 */
    if (register_chrdev_region(devt, device_minor_count, "devtest") < 0)
        return -EBUSY;                                   /* 실패하면 로딩 취소 */
    ...
}

static void __exit devtest_exit(void)
{
    unregister_chrdev_region(devt, device_minor_count);  /* 같은 범위로 반납 */
}
```

![[그림 9] Major 120에서 Minor 0~3을 등록한 모습과 범위가 겹치는 요청](images/fig09.png)

*[그림 9] Major 120에서 Minor 0~3을 등록한 모습과 범위가 겹치는 요청*

등록이 실패하는 대표적인 경우는 **번호 범위가 겹칠 때**다. 위 그림처럼 devtest가 120:0~3을 이미 등록했는데 다른 드라이버가 120:2~4를 요청하면, 2·3번이 겹치므로 실패한다(`-EBUSY`). 콜센터로 치면 이미 다른 회사가 쓰는 번호를 개통하려는 것이다. 겹칠 걱정이 없도록 하려면 `alloc_chrdev_region()`으로 빈 Major 번호를 자동으로 받으면 된다.

| 항목 | register_chrdev_region() | alloc_chrdev_region() |
|---|---|---|
| Major 번호 | 내가 정함 (예: 120) | 커널이 빈 번호를 골라 줌 |
| 장점 | 번호가 항상 같아 mknod 명령을 미리 정해 둘 수 있음 | 다른 드라이버와 겹칠 일이 없음 |
| 단점 | 이미 쓰는 번호면 실패 | 번호가 실행할 때마다 달라질 수 있어 mknod 전에 확인 필요 |
| 번호 확인 방법 | 정한 값 | `MAJOR(dev)` 또는 `cat /proc/devices` |

> **[보충] 등록 결과 확인**
>
> 등록에 성공하면 `cat /proc/devices`의 Character devices 목록에 `120 devtest`처럼 Major 번호와 이름이 나타난다. 다만 이것은 "번호를 개통했다"는 뜻일 뿐, 아직 그 번호로 들어온 요청을 받을 회선(cdev)은 없다. 이 상태에서 `/dev/mydev`를 열면 여전히 ENXIO 오류가 난다. 다음 단계가 필요한 이유다.

---

## 5장 제작 2단계: cdev 객체 만들고 추가하기

두 번째 과정은 **cdev 객체를 만들어 커널에 추가**하는 것이다. cdev는 1단계에서 등록한 번호와, 3단계에서 만들 함수표(file_operations)를 이어 주는 고리다.

![[그림 10] 연결 지도에서 2단계가 채우는 고리: cdev](images/fig10.png)

*[그림 10] 연결 지도에서 2단계가 채우는 고리: cdev*

### 5.1 cdev 구조체

cdev는 문자 디바이스의 핵심 구조체다. "이 번호 범위로 들어온 요청은 이 함수표로 처리하라"는 정보를 담는다.

**코드: cdev 구조체 (linux/cdev.h, 일부)**

```c
struct cdev {
    struct module *owner;                  /* 이 cdev를 사용하는 모듈 */
    const struct file_operations *ops;     /* 연결할 함수표 */
    dev_t dev;                             /* 시작 디바이스 번호 */
    unsigned int count;                    /* Minor 번호 개수 */
    ...
};
```

| 필드 | 의미 |
|---|---|
| `owner` | cdev를 사용하는 모듈. 대부분 `THIS_MODULE`로 초기화한다. 장치가 열려 있는 동안 모듈이 rmmod되지 않도록 막는 데 쓰인다 |
| `ops` | file_operations 객체의 주소 → **드라이버 함수와 연결되는 고리** |
| `dev` | 디바이스 번호(Major 번호와 Minor 시작 번호) → **디바이스 파일과 연결되는 고리** |
| `count` | Minor 번호 개수 → dev부터 몇 개의 번호를 이 cdev가 맡는지 |

이 중 **ops, dev, count**가 연결의 핵심이다. `dev`와 `count`가 "어떤 번호 범위를 맡을지"를 정해 디바이스 파일 쪽과 이어지고, `ops`가 "그 요청을 어느 함수에게 줄지"를 정해 드라이버 함수 쪽과 이어진다. 위 예에서 `dev = 120:0`, `count = 4`이면 이 cdev는 120:0~120:3을 맡는다.

`THIS_MODULE`은 지금 빌드 중인 모듈 자신을 가리키는 매크로다. 모듈을 빌드하면 `모듈이름.mod.c` 파일에 `__this_module`이라는 `struct module` 변수가 자동으로 생기고, `THIS_MODULE`은 그 주소(`&__this_module`)가 된다. 모듈이 아니라 커널에 포함해 빌드하면 `THIS_MODULE`은 `NULL`(`(struct module *)0`)이다.

> **[주의] 2단계에서는 함수표의 "자리"만 연결한다**
>
> 2단계에서 `ops`에 넣는 file_operations 객체는 아직 `.owner = THIS_MODULE`만 있는 빈 표여도 된다. 2단계의 목적은 cdev가 **어느 함수표를 볼지** 연결해 두는 것이고, 표의 칸(`.open`, `.read` 등)에 실제 함수를 채우는 일은 3단계에서 한다. 칸이 비어 있으면 그 시스템 콜은 기본 동작(6.3절)만 한다.

### 5.2 문자 디바이스 등록 API

| 함수 | 하는 일 |
|---|---|
| `struct cdev *cdev_alloc(void);` | cdev 객체를 **동적으로 할당**하고 기본값으로 초기화. 실패 시 NULL 리턴. 사용 예: `my_cdev = cdev_alloc(); my_cdev->ops = &my_fops;` |
| `void cdev_init(struct cdev *cdev, const struct file_operations *fops);` | **이미 있는 cdev 객체**(전역 변수 등)를 초기화하고 file_operations를 연결. 사용 예: `struct cdev my_cdev; cdev_init(&my_cdev, &my_fops);` |
| `int cdev_add(struct cdev *p, dev_t dev, unsigned count);` | **문자 디바이스 등록**: cdev 객체를 커널에 포함시킴. `dev`는 Major 번호와 Minor 시작 번호, `count`는 Minor 번호의 개수. 성공 시 0, 실패 시 음수 리턴 |
| `void cdev_del(struct cdev *p);` | **문자 디바이스 해제**: cdev 객체를 커널에서 제거 |

cdev 객체를 준비하는 방법은 두 가지이고, 어느 쪽이든 마지막에 `cdev_add()`로 커널에 넣는다.

![[그림 11] cdev_alloc() 방식과 cdev_init() 방식의 cdev와 file_operations 연결](images/fig11.png)

*[그림 11] cdev_alloc() 방식과 cdev_init() 방식의 cdev와 file_operations 연결*

| 항목 | cdev_alloc() 방식 | cdev_init() 방식 |
|---|---|---|
| cdev 객체 위치 | 커널이 동적으로 할당한 메모리 (`my_cdev`는 포인터) | 드라이버가 선언한 구조체 변수 (`my_cdev` 자체가 cdev) |
| ops 연결 | `my_cdev->ops = &my_fops;` 직접 대입 | `cdev_init(&my_cdev, &my_fops);`가 연결 |
| owner 설정 | `my_cdev->owner = THIS_MODULE;` | `my_cdev.owner = THIS_MODULE;` |
| 메모리 해제 | `cdev_del()` 후 사용이 끝나면 커널이 자동 해제 | 변수이므로 해제할 것 없음 |

> **[주의] cdev_alloc()과 cdev_init()을 함께 쓰지 않는다**
>
> `cdev_alloc()`으로 받은 객체에 다시 `cdev_init()`을 호출하면, 동적 할당 객체라는 표시까지 지워져 나중에 메모리가 해제되지 않는다. `cdev_alloc()` 방식에서는 `ops`와 `owner`를 직접 대입하고, `cdev_init()`은 구조체 변수에만 쓴다.

> **[주의] cdev_add()가 끝나는 순간 장치가 열린다**
>
> `cdev_add()`가 성공하면 그 즉시 응용 프로그램이 장치를 열 수 있다. 따라서 드라이버가 쓸 버퍼 할당 같은 준비는 `cdev_add()` **전에** 모두 끝내 두어야 한다. 또 종료할 때는 반대 순서로 `cdev_del()` → 번호 반납(`unregister_chrdev_region()`) → 버퍼 해제 순으로 정리한다.

### 5.3 [EX10-03] cdev 동적 할당 후 문자 디바이스 등록

**1. cdev 객체 포인터 및 file_operations 객체 정의**

```c
static struct cdev *my_cdev;
static const struct file_operations my_fops = {
    .owner = THIS_MODULE,          /* 아직 함수 칸은 비어 있음 */
};
```

**2. cdev 객체 동적 할당 및 초기화 후 문자 디바이스 등록** → insmod 시 실행됨 (1단계의 번호 등록 뒤에)

```c
my_cdev = cdev_alloc();
my_cdev->ops = &my_fops;           /* 함수표 연결 */
my_cdev->owner = THIS_MODULE;
ret = cdev_add(my_cdev, devt, device_minor_count);   /* 120:0부터 4개 */
```

**3. 문자 디바이스 해제** → rmmod 시 실행됨 (번호 반납 앞에)

```c
cdev_del(my_cdev);
```

**4. 동작 확인** → 문자 디바이스(cdev)의 등록 상태를 확인하는 특별한 방법은 없다. 디바이스 파일을 만들어 열어 보았을 때 ENXIO 오류가 사라지면 연결된 것이다.

**실습 결과: 모듈 로딩과 언로딩**

```console
$ sudo insmod devtest.ko
$ sudo rmmod devtest
```

### 5.4 [EX10-04] 전통적인 문자 디바이스 등록

1단계(번호 등록)와 2단계(cdev 등록)를 한 번에 하는 예전 방식의 함수도 있다.

| 함수 | 하는 일 |
|---|---|
| `int register_chrdev(unsigned int major, const char *name, const struct file_operations *fops);` | 전통적인 문자 디바이스 등록 함수. 내부적으로 위와 같은 방법으로 디바이스 번호를 등록하고 cdev 객체를 커널에 추가한다. 단, **Minor 번호는 무조건 0부터 256개**를 할당한다. major에 0을 주면 Major 번호를 자동 할당해 리턴한다 |
| `void unregister_chrdev(unsigned int major, const char *name);` | 전통적인 문자 디바이스 해제 함수. 같은 방법으로 cdev 객체를 제거하고 디바이스 번호를 반납한다 |

**코드: 전통적인 방법의 등록과 해제**

```c
ret = register_chrdev(device_major, "my_device", &my_fops);   /* 등록 */
unregister_chrdev(device_major, "my_device");                 /* 해제 */
```

**실습 결과: 전통적인 방법으로 등록한 뒤 /proc/devices 확인**

```console
$ sudo insmod devtest.ko
$ cat /proc/devices
Character devices:
...
120 my_device
$ sudo rmmod devtest
```

![[그림 12] register_chrdev()와 분리된 등록 방식이 차지하는 Minor 번호 범위](images/fig12.png)

*[그림 12] register_chrdev()와 분리된 등록 방식이 차지하는 Minor 번호 범위*

> **[질문 답변] register_chrdev()가 한 번에 되어 더 편한데, 왜 단계를 나눈 방법을 쓰는가?**
>
> `register_chrdev()`는 편하지만 세부 조절이 안 된다. 단계를 나눈 방법(`register_chrdev_region` + `cdev_add`)이 권장되는 이유는 다음과 같다.
>
> - **Minor 번호를 필요한 만큼만 쓴다.** `register_chrdev()`는 장치가 4개뿐이어도 Minor 0~255를 모두 차지한다. 나눈 방법은 `count`로 정확히 4개만 등록하므로, 나머지는 다른 드라이버가 쓸 수 있다(위 그림).
> - **Minor 시작 번호와 범위를 고를 수 있다.** 0번이 아닌 번호부터, 256개보다 많이도 등록할 수 있다(Minor는 20비트).
> - **cdev를 드라이버의 장치 구조체 안에 넣을 수 있다.** 장치마다 cdev를 하나씩 두고 `cdev_init()`으로 연결하면, open 때 cdev에서 그 장치의 정보를 바로 찾을 수 있다. 실제 드라이버에서 흔한 구조다.
> - **각 단계의 실패를 따로 처리할 수 있다.** 번호 등록과 cdev 추가 중 어디서 실패했는지 알고, 그 단계까지만 되돌릴 수 있다.

> **[질문 답변] 전통적인 방법이 현재에도 지원되는 이유는?**
>
> **하위 호환성** 때문이다. `register_chrdev()`는 리눅스 초창기부터 쓰여 온 함수라서, 이 함수를 쓰는 기존 드라이버가 커널 안팎에 많다. 지원을 끊으면 그 드라이버들을 모두 고쳐야 한다. 그래서 커널은 이 함수를 남겨 두되, 내부는 새 방식(번호 등록 + cdev 추가)으로 구현해 동작을 하나로 맞춰 두었다. 새로 만드는 드라이버에는 단계를 나눈 방법을 쓴다.

---

## 6장 제작 3단계: file_operations 함수 구현

세 번째 과정은 **file_operations 구조체의 각 칸에 들어갈 함수를 구현**하는 것이다. 1·2단계로 "번호 → cdev → 함수표"의 연결이 만들어졌으니, 이제 함수표의 칸에 실제로 일할 함수를 채우면 연결 지도가 완성된다.

![[그림 13] 연결 지도에서 3단계가 채우는 고리: file_operations와 드라이버 함수](images/fig13.png)

*[그림 13] 연결 지도에서 3단계가 채우는 고리: file_operations와 드라이버 함수*

이 장은 먼저 응용 프로그램의 `open()`이 지도를 따라 드라이버 함수에 도착하는 과정을 보고(6.1절), 그 과정에서 쓰이는 file 구조체(6.2절)와 file_operations 구조체(6.3절)를 본 뒤, 함수를 하나씩 구현한다(6.4~6.8절). 마지막에 세 단계를 정리한다(6.9절).

### 6.1 xxx_open이 호출되는 과정

응용 프로그램이 디바이스 파일을 open하면 커널은 다음 순서로 일한다. 이 과정은 3.4절의 연결 지도에서 점선(위 줄과 아래 줄을 잇는 부분)이 실제로 어떻게 이어지는지를 보여 준다.

![[그림 14] 응용 프로그램이 /dev/mydev를 open할 때 커널이 구조를 연결하고 xxx_open을 호출하는 과정](images/fig14.png)

*[그림 14] 응용 프로그램이 /dev/mydev를 open할 때 커널이 구조를 연결하고 xxx_open을 호출하는 과정*

1. **문자 디바이스가 이미 등록된 상태**: insmod 때 1·2단계가 끝나 있다. cdev에는 `dev = 120:0`, `count = 4`, `ops = &my_fops`가 들어 있고, `my_fops`의 칸에는 `xxx_open` 등이 연결되어 있다(아래 줄).
2. **응용 프로그램에서 mydev를 open**: `fd = open("/dev/mydev", O_RDWR);`
3. **커널에 mydev 관련 구조 생성**: 커널은 경로를 따라 `/dev/mydev`의 dentry와 inode(`i_rdev = 120:0`)를 찾고, 새 **file** 객체를 만들어 `f_path.dentry`로 dentry를 가리키게 한 뒤, 태스크의 `files_struct`의 빈 칸(`fd_array[3]`)에 넣는다(위 줄).
4. **f_op를 my_fops와 연결**: 커널은 inode의 `i_rdev`(120:0)를 보고, 이 번호를 범위 안에 가진 cdev를 찾는다. 찾은 cdev의 `ops`(`my_fops`)를 file의 `f_op`에 넣는다. **이 순간 위 줄과 아래 줄이 이어진다.**
5. **xxx_open을 호출**: `f_op->open`, 즉 `xxx_open()`을 호출한다. 성공하면 `open()`은 fd 3을 리턴하고, 이후 `read(3, …)`, `write(3, …)`는 file의 `f_op`를 통해 곧바로 `xxx_read()`, `xxx_write()`로 간다.

> **[보충] ④ 단계를 맡는 커널 함수 chrdev_open()**
>
> 문자 디바이스 파일을 처음 열면 file의 `f_op`에는 모든 문자 디바이스가 공통으로 쓰는 임시 함수표가 들어간다. 그 표의 open 함수인 `chrdev_open()`이 `i_rdev`로 cdev를 찾고, 찾은 cdev를 inode의 `i_cdev`에 기억해 둔 뒤(3.2절), `f_op`를 cdev의 `ops`로 바꿔 끼우고 드라이버의 open을 호출한다. 찾는 cdev가 없으면 이때 ENXIO를 돌려준다. 2.2절에서 `cat /dev/mycdev`가 실패한 지점이 바로 여기다.

> **[주의] file 객체는 open할 때 생긴다**
>
> `mknod`로 디바이스 파일을 만들 때 생기는 것은 inode뿐이다. file 객체는 응용 프로그램이 `open()`할 때마다 새로 만들어지고 `close()`하면 없어진다. 그래서 같은 디바이스 파일을 두 프로그램이 열면 inode는 하나, file은 둘이다.

### 6.2 열린 디바이스 파일을 표현하는 file 구조체

**코드: file 구조체 (linux/fs.h, 일부)**

```c
struct file {
    loff_t f_pos;                          /* 읽고 쓰는 위치 */
    unsigned int f_flags;                  /* open() 때 준 플래그 */
    const struct file_operations *f_op;    /* 이 파일의 함수표 (6.1절 ④에서 연결) */
    void *private_data;                    /* 드라이버가 자유롭게 쓰는 칸 */
    ...
};
```

| 필드 | 의미 |
|---|---|
| `f_pos` | 읽고 쓰는 위치를 나타냄 → 위치의 범위와 증감 방법은 **드라이버 의존적**. 커널은 값을 함수에 넘겨 줄 뿐, 늘리고 줄이는 것은 드라이버가 정함 |
| `f_flags` | `O_RDWR`, `O_RDONLY`, `O_NONBLOCK` 같은 파일 플래그(`linux/fcntl.h`에 정의). `O_NONBLOCK`이면 기다리지 않는 Nonblocking 모드로 동작해야 함(추후 논의) |
| `f_op` | 해당 파일의 file_operations 객체를 가리킴 |
| `private_data` | 드라이버가 자유롭게 사용 가능한 변수. 대부분 open 시 공간을 할당하고 release 시 해제함. 주로 드라이버에서 사용하는 객체(장치 구조체 등)를 연결함 |

동일한 파일이더라도 **열기 횟수만큼 file 객체가 생성**된다. 그래서 `f_pos`와 `private_data`는 "이 사람이 연 것"마다 따로 관리할 수 있다.

### 6.3 file_operations 구조체

file_operations는 "시스템 콜 → 드라이버 함수"의 대응표다. 칸마다 함수 포인터가 있고, 비어 있는(NULL) 칸은 정해진 기본 동작을 한다.

| 칸 (함수 포인터 형식) | 호출되는 때 | NULL일 때 |
|---|---|---|
| `struct module *owner;` | — (함수가 아님) file_operations를 소유한 모듈. 대부분 `THIS_MODULE`. 파일이 열려 있는 동안 모듈이 rmmod되지 않게 함 | — |
| `int (*open)(struct inode *, struct file *);` | `open()` 시스템 콜 | open은 항상 성공 |
| `int (*release)(struct inode *, struct file *);` | `close()` 시스템 콜 (그 file을 마지막으로 닫을 때) | close는 항상 성공 |
| `ssize_t (*read)(struct file *, char __user *, size_t, loff_t *);` | `read()` 시스템 콜 | `-EINVAL` 리턴 |
| `ssize_t (*write)(struct file *, const char __user *, size_t, loff_t *);` | `write()` 시스템 콜 | `-EINVAL` 리턴 |
| `loff_t (*llseek)(struct file *, loff_t, int);` | `lseek()` 시스템 콜 | `-ESPIPE` 리턴 (위치 이동 불가) |
| `long (*unlocked_ioctl)(struct file *, unsigned int, unsigned long);` | `ioctl()` 시스템 콜 | `-ENOTTY` 리턴 |

> **[주의] llseek가 NULL이면**
>
> llseek 칸이 NULL일 때 "동작을 예상할 수 없다"고 설명하는 자료가 있지만, 최근 커널(6.x)에서는 `lseek()`이 **ESPIPE 오류**(위치 이동 불가)로 실패하도록 정해져 있다. 파일 위치 개념이 없는 장치는 비워 두면 되고, 위치 이동을 지원하려면 직접 구현하거나 커널이 제공하는 `default_llseek`, `noop_llseek` 등을 넣는다.

`__user`는 해당 변수가 **유저 공간의 주소**임을 명시하는 표시다. 컴파일 결과에는 아무 영향이 없지만, 커널의 정적 분석 도구(sparse, `make C=1`)가 "유저 주소를 커널에서 직접 읽는다" 같은 잘못된 사용을 찾아내는 데 쓴다. 왜 직접 읽으면 안 되는지는 6.5절에서 설명한다.

### 6.4 xxx_open과 xxx_release

`xxx_open`은 주로 **디바이스의 에러 상태 체크와 디바이스 초기화**를 진행한다. `xxx_release`는 주로 `xxx_open`과 **반대 작업**(정리)을 진행한다.

| 응용 프로그램 | 드라이버 함수 | 인자 대응 |
|---|---|---|
| `int open(const char *pathname, int flags);` | `int xxx_open(struct inode *inode, struct file *filp);` | pathname → 커널이 찾은 inode(`iminor(inode)`로 Minor 번호 추출) / flags → `filp->f_flags` |
| `int close(int fd);` | `int xxx_release(struct inode *inode, struct file *filp);` | fd → 커널이 찾은 filp와 그 inode |

드라이버는 `filp->private_data`를 자체적으로 사용할 수 있다. 예를 들어 open에서 Minor 번호에 맞는 장치 구조체의 주소를 넣어 두면, 이후 read·write에서는 `filp->private_data`만 보고 바로 그 장치를 다룰 수 있다.

![[그림 15] 드라이버 함수의 리턴 값이 응용 프로그램에 전달되는 방식](images/fig15.png)

*[그림 15] 드라이버 함수의 리턴 값이 응용 프로그램에 전달되는 방식*

> **[질문 답변] xxx_open은 음수 errno를 리턴하는데, 실제 open()은 -1을 리턴하는가?**
>
> 그렇다. 커널 안의 함수들은 "0 이상은 성공, 음수는 실패 원인"이라는 규칙으로 값을 돌려준다. `xxx_open()`이 `-EBUSY`를 리턴하면 시스템 콜도 -16(EBUSY)을 유저 공간으로 돌려준다. 그러면 C 라이브러리(glibc)의 `open()` 래퍼 함수가 이 값을 보고 전역 변수 `errno`에 16(EBUSY)을 넣고, 프로그램에는 **-1**을 리턴한다. 프로그램은 -1로 실패를 알고, `errno`나 `perror()`로 원인을 확인한다.
>
> 성공이면 `xxx_open()`은 0을 리턴하고, 커널이 미리 정해 둔 fd 번호(예: 3)가 `open()`의 리턴 값이 된다. `xxx_release()`도 같아서 0이면 `close()`는 0을, 음수면 -1(errno 설정)을 리턴한다. read·write·ioctl도 모두 같은 규칙이다.

#### [EX10-05] device_open과 device_release 구현

**1. device_open, device_release 함수 추가 및 file_operations 객체 정의**

```c
static int device_open(struct inode *inode, struct file *filp)
{
    printk("devtest: device_open(minor = %d)\n", iminor(inode));   /* 몇 번 장치? */
    return 0;                                                      /* 성공 */
}

static int device_release(struct inode *inode, struct file *filp)
{
    printk("devtest: device_release\n");
    return 0;
}

static const struct file_operations my_fops = {
    .owner   = THIS_MODULE,
    .open    = device_open,       /* 3단계: 빈 칸에 함수를 채움 */
    .release = device_release,
};
```

5.3절에서 `.owner`만 있던 `my_fops`에 `.open`, `.release` 칸이 채워졌다. cdev의 `ops`는 이미 이 `my_fops`를 가리키고 있으므로(2단계), 다른 코드는 바꿀 필요가 없다. 디바이스 파일을 만들고 열어 보면 연결이 완성된 것을 확인할 수 있다.

**실습 결과: open과 close가 드라이버 함수로 연결되는지 확인 (예)**

```console
$ sudo insmod devtest.ko
$ sudo mknod /dev/mydev1 c 120 1      # 디바이스 파일 쪽 줄 만들기
$ cat /dev/mydev1                     # open → read(NULL) → close
cat: /dev/mydev1: Invalid argument    # read 칸이 아직 비어 EINVAL
$ dmesg | tail -2
[  812.350121] devtest: device_open(minor = 1)
[  812.350167] devtest: device_release
```

`cat`은 open → read → close를 차례로 호출한다. open과 close는 드라이버 함수가 불렸고(dmesg), read는 칸이 비어 있어 EINVAL이 났다. 2장에서 같은 명령이 ENXIO로 실패했던 것과 비교하면, 이제 번호가 개통되고 회선이 연결되어 상담원이 전화를 받는 상태가 된 것이다. 이어서 read 칸을 채운다.

### 6.5 xxx_read

`xxx_read`는 디바이스에서 데이터를 읽어 응용 프로그램에 넘긴다.

| 응용 프로그램 | 드라이버 함수 |
|---|---|
| `ssize_t read(int fd, void *buf, size_t count);` | `ssize_t xxx_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos);` |

| 인자·리턴 | 의미 |
|---|---|
| `filp` | fd에 해당하는 file 객체 |
| `buf` | 읽은 데이터를 저장할 **유저 공간의 버퍼 주소** |
| `count` | 읽을 데이터의 최대 바이트 수 |
| `*f_pos` | 읽기 시작 위치 (필요 시 드라이버가 업데이트) |
| 양수 리턴 | 읽은 바이트 수 → `read()`가 그대로 리턴 |
| 0 리턴 | 더 읽을 데이터 없음(파일 끝) → `read()`가 0 리턴 |
| 음수 리턴 (주로 `-EINTR`, `-EFAULT`) | `read()`는 -1 리턴, errno 설정 |

`buf`는 유저 공간의 주소이므로, 드라이버는 이 주소에 직접 쓰지 않고 아래 함수를 이용하여 유저 공간으로 복사해야 한다.

| 항목 | copy_to_user() — 커널 → 유저 복사 (linux/uaccess.h) |
|---|---|
| 원형 | `unsigned long copy_to_user(void __user *to, const void *from, unsigned long n);` |
| `to` | 유저 공간 주소 (복사될 곳). `xxx_read()`의 `buf` |
| `from` | 커널 공간 주소 (원래 데이터). 드라이버 버퍼 |
| `n` | 복사할 바이트 수 |
| 리턴 | 복사하지 **못한** 바이트 수. 0이면 성공, 0이 아니면 드라이버는 `-EFAULT`를 리턴 |

![[그림 16] read()의 인자가 xxx_read로 전달되고 copy_to_user로 데이터가 유저 버퍼에 복사되는 흐름](images/fig16.png)

*[그림 16] read()의 인자가 xxx_read로 전달되고 copy_to_user로 데이터가 유저 버퍼에 복사되는 흐름*

위 그림처럼 응용 프로그램이 `read(fd, buf, 10)`을 하면 `buf`의 주소와 `count = 10`이 그대로 `xxx_read()`에 넘어온다. 드라이버 버퍼에 데이터가 20바이트 있어도 `count`가 10이므로 10바이트만 `copy_to_user()`로 복사하고 10을 리턴한다. 남은 10바이트는 다음 read 때 읽힌다.

> **[질문 답변] 유저 공간의 주소를 커널 공간에서 직접 사용하면 어떤 문제가 있는가?**
>
> - **잘못된 주소일 수 있다.** 응용 프로그램은 실수로든 일부러든 아무 값이나 넘길 수 있다. 만약 커널 영역의 주소를 넘겼는데 드라이버가 그대로 쓰면, 일반 프로그램이 커널 메모리를 덮어쓰게 만드는 보안 구멍이 된다. `copy_to_user()`/`copy_from_user()`는 그 주소가 정말 유저 영역인지 먼저 검사한다.
> - **그 순간 물리 메모리에 없을 수 있다.** 가상 메모리는 프로세스마다 따로 있지만 물리 메모리는 모두가 나눠 쓰는 공간이다. 물리 메모리가 부족하면 커널은 프로세스 A가 쓰던 페이지를 디스크로 내보내고(swap out) 그 자리를 프로세스 B에게 준다. 나중에 A의 그 주소에 접근하면 페이지 폴트가 나고, 커널이 디스크에서 다시 읽어 와야(swap in) 한다. 아직 한 번도 쓰지 않은 페이지도 물리 메모리가 배정되지 않았을 수 있다. 복사 함수는 이런 페이지 폴트를 안전하게 처리하지만, 드라이버가 포인터로 직접 읽다가 폴트가 나면 커널 오류(oops)가 된다.
> - **하드웨어가 막는다.** 최근 CPU는 커널이 유저 메모리에 함부로 접근하지 못하도록 막는 기능(ARM의 PAN, x86의 SMAP)이 있어서, 직접 접근하면 그 자체로 폴트가 난다. 복사 함수는 이 보호를 잠깐 정식으로 풀고 복사한다.
>
> 그래서 유저 주소는 반드시 **"검사 + 폴트 처리 + 복사"를 한 번에 해 주는** `copy_to_user()`/`copy_from_user()`로만 다룬다.

> **[질문 답변] 시그널 변경 함수로 SIGINT의 행동 양식을 바꿀 수 있는가?**
>
> 바꿀 수 있다. 바꾸는 쪽은 **응용 프로그램**이다. 응용 프로그램이 `signal()`이나 `sigaction()`으로 SIGINT의 행동 양식을 정하고, 이 설정에 따라 드라이버에서 기다리던 시스템 콜의 결과도 달라진다. 바꿀 수 있는 행동 양식은 세 가지다.
>
> | 설정 | 코드 예 | Ctrl+C를 누르면 |
> |---|---|---|
> | 기본 동작 | `signal(SIGINT, SIG_DFL);` | 프로세스 종료 |
> | 무시 | `signal(SIGINT, SIG_IGN);` | 아무 일도 없음 |
> | 처리 함수 등록 | `signal(SIGINT, my_handler);` | `my_handler()`가 실행되고 프로그램은 계속됨 |
>
> `signal()`은 간단한 옛 방식이고, 지금은 세부 옵션을 줄 수 있는 `sigaction()`을 권장한다.
>
> **코드: sigaction()으로 SIGINT 처리 함수 등록 (응용 프로그램)**
>
> ```c
> void my_handler(int sig) { /* Ctrl+C를 받았을 때 할 일 */ }
>
> struct sigaction sa = { 0 };
> sa.sa_handler = my_handler;      /* 처리 함수 등록 */
> sa.sa_flags = SA_RESTART;        /* 끊긴 시스템 콜을 자동으로 다시 실행 */
> sigaction(SIGINT, &sa, NULL);
> ```
>
> 드라이버가 데이터를 기다리며 `wait_event_interruptible()`로 잠들어 있을 때 Ctrl+C를 누르면, 응용 프로그램의 설정에 따라 결과가 갈린다.
>
> | 응용 프로그램의 설정 | 드라이버 쪽 | read()의 결과 |
> |---|---|---|
> | 기본 동작 | 잠에서 깨어 `-ERESTARTSYS` 리턴 | 프로세스가 종료되어 돌아오지 않음 |
> | 무시 (SIG_IGN) | 시그널이 버려져 깨지 않고 계속 기다림 | 데이터가 올 때까지 계속 대기 |
> | 처리 함수 + SA_RESTART | `-ERESTARTSYS` 리턴 | 처리 함수 실행 후 커널이 `read()`를 자동으로 다시 호출. 프로그램은 끊긴 줄 모름 |
> | 처리 함수만 (SA_RESTART 없음) | `-ERESTARTSYS` 리턴 | 처리 함수 실행 후 `read()`가 -1, `errno = EINTR` (앞의 표에서 read의 음수 리턴 `-EINTR`) |
>
> 드라이버 코드는 네 경우 모두 똑같다. 시그널이 오면 `-ERESTARTSYS`를 돌려줄 뿐이고, 그 뒤 어떻게 할지는 커널이 응용 프로그램의 `sigaction()` 설정을 보고 정한다. 드라이버가 `-ERESTARTSYS`를 돌려주는 이유가 바로 이 선택을 응용 프로그램에 맡기기 위해서다.
>
> - **SIGKILL과 SIGSTOP은 바꿀 수 없다.** 어떤 프로그램이든 강제로 끝내거나 멈출 수 있어야 하므로, 이 둘에 `sigaction()`을 쓰면 실패한다. 그래서 드라이버가 `wait_event_killable()`로 기다리면 SIGKILL에만 깨어난다.
> - **잠시 막아 두기도 할 수 있다.** `sigprocmask()`로 SIGINT를 막아 두면(block) 시그널이 버려지지 않고 보류되었다가, 막기를 풀 때 전달된다.
> - **드라이버가 응용 프로그램의 설정을 바꾸지는 않는다.** `sigaction()`은 유저 프로세스가 자기 설정을 바꾸는 시스템 콜이다. 커널 안에는 시그널을 보내는 `send_sig()`나 커널 스레드용 `allow_signal()` 같은 함수가 있지만, 드라이버가 응용 프로그램의 SIGINT 처리 방식을 대신 바꾸는 것은 정상적인 설계가 아니다.

### 6.6 xxx_write

`xxx_write`는 응용 프로그램이 준 데이터를 디바이스에 쓴다. 구조는 read와 같고 데이터의 방향만 반대다.

| 응용 프로그램 | 드라이버 함수 |
|---|---|
| `ssize_t write(int fd, const void *buf, size_t count);` | `ssize_t xxx_write(struct file *filp, const char __user *buf, size_t count, loff_t *f_pos);` |

| 인자·리턴 | 의미 |
|---|---|
| `buf` | 쓸 데이터가 저장된 **유저 공간의 버퍼 주소** |
| `count` | buf에 들어 있는 유효한 바이트 수 |
| `*f_pos` | 쓰기 시작 위치 (필요 시 드라이버가 업데이트) |
| 양수 리턴 | 실제로 쓴 바이트 수 → `write()`가 그대로 리턴 |
| 0 / 음수 리턴 | `write()`가 0 / -1(errno 설정) 리턴 |

`buf`는 유저 공간의 주소이므로, 아래 함수를 이용하여 커널 공간으로 복사한 후 사용해야 한다.

| 항목 | copy_from_user() — 유저 → 커널 복사 (linux/uaccess.h) |
|---|---|
| 원형 | `unsigned long copy_from_user(void *to, const void __user *from, unsigned long n);` |
| `to` | 커널 공간 주소 (복사될 곳). 드라이버 버퍼 |
| `from` | 유저 공간 주소 (원래 데이터). `xxx_write()`의 `buf` |
| `n` | 복사할 바이트 수 |
| 리턴 | 복사하지 **못한** 바이트 수. 0이면 성공, 0이 아니면 드라이버는 `-EFAULT`를 리턴 |

두 함수를 나란히 놓으면 방향만 반대이고 나머지는 같다.

| 항목 | copy_to_user() | copy_from_user() |
|---|---|---|
| 복사 방향 | 커널 → 유저 | 유저 → 커널 |
| 주로 쓰는 곳 | `xxx_read()`, ioctl의 READ 방향(`_IOR`) | `xxx_write()`, ioctl의 WRITE 방향(`_IOW`) |
| `__user`가 붙은 인자 | `to` (첫 번째) | `from` (두 번째) |
| 인자 순서 | (받을 곳, 보낼 곳, 크기) — memcpy와 같음 | (받을 곳, 보낼 곳, 크기) — memcpy와 같음 |
| 리턴 | 못 한 바이트 수 (0 = 성공) | 못 한 바이트 수 (0 = 성공) |
| sleep | 할 수 있음 (페이지 폴트) | 할 수 있음 (페이지 폴트) |

> **[주의] 두 함수는 sleep할 수 있다**
>
> 유저 페이지가 swap out되어 있으면 페이지 폴트를 처리하며 디스크 읽기를 기다리느라 sleep할 수 있으므로, spinlock을 잡은 상태나 인터럽트 핸들러 안에서는 쓰면 안 된다. 다만 "Ctrl+C가 오면 중단되는 interruptible sleep 함수"는 아니다. 시그널이 와도 대개 복사를 끝까지 마치고, 시그널은 유저 공간으로 돌아가기 직전에 처리된다(6.5절 질문 답변).

![[그림 17] 드라이버 버퍼가 26바이트일 때 30바이트 쓰기 요청을 처리하는 예](images/fig17.png)

*[그림 17] 드라이버 버퍼가 26바이트일 때 30바이트 쓰기 요청을 처리하는 예*

예를 들어 드라이버 버퍼가 26바이트인데 응용 프로그램이 30바이트를 쓰려 하면, 드라이버는 들어갈 수 있는 26바이트만 복사하고 26을 리턴한다. 10바이트를 쓰면 10바이트를 모두 복사하고 10을 리턴한다. 쓸 길이(`wlen`)는 **"남은 버퍼 공간"과 `count` 중 작은 값**이다. `copy_from_user()`가 0이 아닌 값을 돌려주면 유저 주소가 잘못된 것이므로 `-EFAULT`를 리턴한다. 7장의 실습 드라이버가 바로 이 방식이다.

**코드: 쓸 길이 계산과 복사 (7장 실습의 핵심)**

```c
wlen = buf_size - my_buf[minor].wr;          /* 남은 공간 */
if (wlen > count)
    wlen = count;                            /* 요청보다 많이 쓰지 않음 */
if (copy_from_user(my_buf[minor].buf + my_buf[minor].wr, buf, wlen))
    return -EFAULT;                          /* 주로 잘못된 유저 주소 */
my_buf[minor].wr += wlen;
return wlen;                                 /* 실제로 쓴 바이트 수 */
```

### 6.7 xxx_ioctl

read나 write로 표현하기 어려운 동작은 **ioctl**로 한다. 장치 설정 바꾸기, 상태 조회, 버퍼 비우기처럼 "데이터를 주고받는 것"이 아니라 "장치를 조종하는 것"이 주 용도다. 물론 read·write처럼 데이터를 주고받게 만들 수도 있지만, 데이터 흐름은 read·write로, 제어는 ioctl로 나누는 것이 관례다.

| 응용 프로그램 | 드라이버 함수 |
|---|---|
| `int ioctl(int fd, unsigned long request, ...);` | `long xxx_ioctl(struct file *filp, unsigned int cmd, unsigned long arg);` |

| 인자·리턴 | 의미 |
|---|---|
| `cmd` | ioctl 번호 (무슨 동작을 할지, 6.8절). 응용 프로그램의 `request` |
| `arg` | ioctl 인자. 응용 프로그램의 세 번째 인자(`...`). 없을 수도 있음 |
| 양수 / 0 / 음수 리턴 | `ioctl()`이 그대로 / 0 / -1(errno 설정) 리턴 |

ioctl 인자는 **cmd에 의존적**이다. 어떤 cmd는 인자가 없어 `arg`가 의미 없고, 어떤 cmd는 정수 값을, 어떤 cmd는 구조체를 주고받는다. 응용 프로그램의 `...`(가변 인자)은 무엇이든 받을 수 있다는 뜻이지만, 커널은 이를 `unsigned long` 하나로 받는다. 그래서 실제로 값을 넘길 때는 보통 **포인터(주소)를 넘기고**, 드라이버는 그 주소를 맞는 포인터 타입으로 바꿔 copy 함수로 읽는다.

![[그림 18] ioctl 인자로 정수의 주소를 넘기고 드라이버가 포인터 타입으로 바꿔 복사하는 과정](images/fig18.png)

*[그림 18] ioctl 인자로 정수의 주소를 넘기고 드라이버가 포인터 타입으로 바꿔 복사하는 과정*

**코드: ioctl 인자를 포인터로 주고받기**

```c
/* 응용 프로그램 */
int uarg = 12345678;
ret = ioctl(fd, MY_IOCTL_CMD_TWO, &uarg);       /* 1. 포인터로 전달 */

/* 드라이버 */
long device_ioctl(struct file *filp, unsigned int cmd,
                  unsigned long arg)            /* 2. unsigned long으로 받음 */
{
    int data;
    if (copy_from_user(&data, (int __user *)arg, sizeof(int))) {   /* 3. 포인터 타입으로 가공 */
        return -EFAULT;
    }
    ...
}
```

위 그림의 예에서 `uarg`의 주소가 0x1000이면, 커널에 넘어오는 `arg`는 숫자 0x1000이다. 이것은 유저 주소이므로 6.5절의 이유로 직접 읽지 않고, `(int __user *)arg`로 "유저 공간의 int 주소"라고 타입을 붙여 `copy_from_user()`로 `data`에 복사한다. 64비트 시스템에서도 `unsigned long`은 포인터와 크기가 같으므로 주소가 잘리지 않는다.

### 6.8 ioctl 번호

ioctl 번호(cmd)는 단순한 일련번호가 아니라 정보를 담은 32비트 값이다.

![[그림 19] ioctl 번호의 비트 구성과 계산 예](images/fig19.png)

*[그림 19] ioctl 번호의 비트 구성과 계산 예*

| 필드 | 크기 | 의미 |
|---|---|---|
| dir | 2비트 | ioctl 인자의 전달 방향 (응용 프로그램 기준). 0: NONE, 1: WRITE, 2: READ, 3: 양방향 |
| size | 14비트 | ioctl 인자가 가리키는 실제 데이터 크기 |
| type | 8비트 | 드라이버마다 배정되는 코드 (매직 번호) |
| nr | 8비트 | 일련 번호 |

ioctl 번호는 다음 매크로를 이용하여 만든다. 방향은 **응용 프로그램(APP) 기준**이라는 점에 주의하자. WRITE는 응용 프로그램이 드라이버에게 데이터를 써 주는 것(드라이버는 `copy_from_user`)이고, READ는 응용 프로그램이 드라이버로부터 읽어 오는 것(드라이버는 `copy_to_user`)이다.

| 매크로 | dir | ioctl 인자 |
|---|---|---|
| `_IO(type, nr)` | NONE | 인자 필요 없음 |
| `_IOR(type, nr, size)` | READ | APP ← D/D |
| `_IOW(type, nr, size)` | WRITE | APP → D/D |
| `_IOWR(type, nr, size)` | WRITE \| READ (양방향) | APP ↔ D/D |

**코드: ioctl 번호 정의 예**

```c
#define MY_IOCTL_MAGIC    'k'                              /* type: 드라이버 코드 */
#define MY_IOCTL_CMD_ONE  _IO(MY_IOCTL_MAGIC, 1)           /* nr 1, 인자 없음 */
#define MY_IOCTL_CMD_TWO  _IOW(MY_IOCTL_MAGIC, 2, int)     /* nr 2, int를 APP→D/D */
```

> **[주의] size 자리에는 sizeof()가 아니라 타입을 쓴다**
>
> `_IOW(MY_IOCTL_MAGIC, 2, int)`처럼 세 번째 인자에는 **타입 이름**을 쓴다. 매크로가 내부에서 `sizeof(int)`를 계산하기 때문이다. `sizeof(int)`라고 쓰면 매크로가 `sizeof(sizeof(int))`를 계산하게 되어, 64비트 시스템에서는 4가 아니라 8(size_t의 크기)이 들어가는 잘못된 번호가 만들어진다.

> **[질문 답변] type은 무슨 의미이고, nr은 왜 서로 다르게 작성해야 하는가?**
>
> **type**(매직 번호)은 "이 ioctl 번호가 어느 드라이버의 것인가"를 나타내는 표시다. 드라이버마다 `'k'`, `'T'`처럼 문자 하나를 정해 모든 명령에 붙인다. 그러면 시스템 전체에서 번호가 겹칠 가능성이 줄고, 실수로 다른 장치에 명령을 보내도 그 드라이버는 `-ENOTTY`로 거절한다. 이미 쓰이는 매직 번호 목록은 커널 소스의 `Documentation/userspace-api/ioctl/ioctl-number.rst`에 있다.
>
> **nr**은 한 드라이버 안에서 명령을 구별하는 번호다. 드라이버는 `switch (cmd)`로 명령을 나누는데, 두 명령의 nr이 같고 dir·size도 같으면 cmd 값이 완전히 같아져 두 명령을 구별할 수 없다. 그래서 명령마다 nr을 1, 2, 3…처럼 다르게 준다.

### 6.9 세 단계 정리: 연결 지도의 완성

4~6장에서 만든 것을 연결 지도에 맞춰 정리하면 다음과 같다. 디바이스 파일 쪽 줄(mknod)과 드라이버 쪽 줄(1~3단계)이 모두 있어야 응용 프로그램의 시스템 콜이 드라이버 함수에 도착한다.

| 연결 고리 | 만드는 코드 | 언제 | 확인 방법 |
|---|---|---|---|
| 디바이스 파일 + inode(i_rdev) | `mknod /dev/mydev c 120 0` | 언제든 (보통 insmod 뒤) | `ls -l /dev/mydev` |
| ① 디바이스 번호 | `register_chrdev_region()` | insmod (시작 함수) | `cat /proc/devices` |
| ② cdev (dev·count·ops) | `cdev_alloc()`/`cdev_init()` + `cdev_add()` | insmod (시작 함수) | open했을 때 ENXIO가 안 남 |
| ③ file_operations 함수 | `.open = xxx_open` 등 | 코드 작성 시 | dmesg에 함수의 printk 출력 |
| file + f_op 연결 | 커널이 자동으로 (6.1절) | 응용 프로그램의 open() | open()이 fd를 리턴 |

| 빠진 것 | 응용 프로그램에서 보이는 결과 | 콜센터 비유 |
|---|---|---|
| 디바이스 파일 (mknod 안 함) | open: No such file or directory (ENOENT) | 연락처에 번호가 없어 전화를 못 검 |
| ① 또는 ② (번호·cdev 미등록) | open: No such device or address (ENXIO) | "없는 번호입니다" |
| ③의 특정 칸 (예: read가 NULL) | read: Invalid argument (EINVAL) | 그 문의를 맡은 상담원이 없음 |
| 모두 있음 | 드라이버 함수가 실행됨 | 상담원이 전화를 받음 |

> **[보충] 디바이스 파일을 자동으로 만드는 방법**
>
> 실제 드라이버는 `class_create()`·`device_create()`로 장치를 알리고, udev가 `/dev`에 디바이스 파일을 자동으로 만든다(6.4부터 `class_create()`는 이름만 받음). mknod 단계만 자동화될 뿐 연결 원리는 같다.

---

## 7장 실습: 버퍼 드라이버 구현

지금까지 배운 세 단계를 모두 써서, 메모리 버퍼를 장치처럼 다루는 문자 드라이버와 이를 시험하는 응용 프로그램을 만든다. 연결 지도의 모든 고리가 한 드라이버 안에서 어떻게 쓰이는지 확인하는 것이 목표다.

### 7.1 [EX10-08] 요구 사항

1. 모듈 로딩 시 Minor 번호의 개수와, 각 Minor 번호에 대응되는 버퍼 크기를 결정한다.
2. 즉 `insmod devtest.ko device_minor_count=2 buf_size=10`을 실행하면 Minor 번호는 2개로, 각 Minor 번호에 대응되는 버퍼의 크기는 10바이트로 설정해야 한다.
3. 디폴트 값은 `device_minor_count`가 4, `buf_size`가 4096이다.
4. Major 번호는 120, Minor 번호는 0부터 Minor 번호의 개수만큼 존재한다(`/dev/mydev0`~`/dev/mydev3` = 120:0~120:3).
5. 각 Minor 번호의 장치는 구조체 배열 `my_buf[MAX_NUM_OF_MINOR]`의 한 요소씩 사용한다.
6. 각 Minor 번호에 대응되는 버퍼(구조체의 `buf` 멤버)는 서로 독립적이며, 모듈 로딩 시 `kmalloc()`으로 생성되고 모듈 언로딩 시 `kfree()`로 제거되어야 한다.
7. 응용 프로그램에서 해당 장치에 `write()`를 하면 데이터가 버퍼에 저장되고, 버퍼가 꽉 찬 경우 더 이상 쓰기가 불가능하다.
8. 응용 프로그램에서 해당 장치에 `read()`를 하면 데이터가 버퍼에서 읽히고, 버퍼가 비어 있는 경우 읽기가 불가능하다.
9. 응용 프로그램에서 해당 장치에 `ioctl()`을 통해 버퍼의 쓰기 가능한 바이트 수를 조회할 수 있고, 버퍼를 초기화할 수 있다(버퍼 초기화란 남아 있는 데이터를 모두 삭제하여 비어 있는 상태로 만드는 것).
10. 응용 프로그램 명령은 다음과 같이 동작해야 한다. `/dev/mydev1~3`도 같은 방식으로 동작해야 한다.

```console
$ ./apptest /dev/mydev0 W 123456    # 최대 6바이트를 버퍼에 쓰기
$ ./apptest /dev/mydev0 R 6         # 최대 6바이트를 버퍼에서 읽기
$ ./apptest /dev/mydev0 I 1         # 버퍼 초기화
$ ./apptest /dev/mydev0 I 2         # 버퍼의 쓰기 가능한 바이트 수를 조회
```

**코드: 장치 구조체**

```c
static struct _my_buf {
    char *buf;    /* kmalloc으로 만든 버퍼 */
    int wr;       /* 다음에 쓸 위치 (지금까지 쓴 바이트 수) */
    int rd;       /* 다음에 읽을 위치 (지금까지 읽은 바이트 수) */
} my_buf[MAX_NUM_OF_MINOR];
```

![[그림 20] Minor 번호마다 독립된 버퍼와 wr·rd 위치 (mydev0에 6바이트를 쓴 상태)](images/fig20.png)

*[그림 20] Minor 번호마다 독립된 버퍼와 wr·rd 위치 (mydev0에 6바이트를 쓴 상태)*

### 7.2 요구 사항과 연결 지도의 대응

요구 사항을 3.4절의 연결 지도에 맞춰 보면, 무엇을 어디에 구현해야 하는지가 분명해진다.

| 연결 고리 | 이 실습에서 | 구현 위치 |
|---|---|---|
| 디바이스 파일 | /dev/mydev0~3 (120:0~3) | 셸에서 mknod (아래 7.4절) |
| ① 디바이스 번호 | `MKDEV(120, 0)`부터 `device_minor_count`개 | `devtest_init()`의 `register_chrdev_region()` |
| ② cdev | `dev = 120:0`, `count = device_minor_count`, `ops = &my_fops` | `devtest_init()`의 `cdev_add()` |
| ③ file_operations | `.read`, `.write`, `.unlocked_ioctl` (+ `.open`, `.release`) | `device_read()` 등 함수 |
| Minor별 장치 구분 | `iminor()`로 Minor 번호를 얻어 `my_buf[minor]` 선택 | 각 함수 첫 줄 |
| 모듈 파라미터 | `device_minor_count`, `buf_size` | `module_param()` |

### 7.3 구현 코드

#### 모듈 로딩·언로딩: 1·2단계

**코드: devtest.c — 파라미터, 시작·종료 함수** [보충: 요구 사항에 맞춘 구현 예]

```c
#define DEVICE_MAJOR      120
#define MAX_NUM_OF_MINOR  4

static int device_minor_count = 4;
static int buf_size = 4096;
module_param(device_minor_count, int, 0444);
module_param(buf_size, int, 0444);

static dev_t devt;
static struct cdev my_cdev;

static int __init devtest_init(void)
{
    int i, ret;

    if (device_minor_count < 1 || device_minor_count > MAX_NUM_OF_MINOR)
        return -EINVAL;

    for (i = 0; i < device_minor_count; i++) {          /* 버퍼 먼저 준비 */
        my_buf[i].buf = kmalloc(buf_size, GFP_KERNEL);
        if (!my_buf[i].buf) { ret = -ENOMEM; goto err_buf; }
        my_buf[i].wr = my_buf[i].rd = 0;
    }
```

**코드: devtest.c — 번호·cdev 등록과 정리 (이어서)**

```c
    devt = MKDEV(DEVICE_MAJOR, 0);
    ret = register_chrdev_region(devt, device_minor_count, "devtest");   /* ① */
    if (ret < 0) goto err_buf;

    cdev_init(&my_cdev, &my_fops);                          /* ② ops 연결 */
    my_cdev.owner = THIS_MODULE;
    ret = cdev_add(&my_cdev, devt, device_minor_count);     /* ② 이 순간부터 열림 */
    if (ret < 0) goto err_region;
    return 0;

err_region:
    unregister_chrdev_region(devt, device_minor_count);
err_buf:
    while (--i >= 0) kfree(my_buf[i].buf);
    return ret;
}

static void __exit devtest_exit(void)
{
    int i;
    cdev_del(&my_cdev);                                     /* 역순으로 정리 */
    unregister_chrdev_region(devt, device_minor_count);
    for (i = 0; i < device_minor_count; i++)
        kfree(my_buf[i].buf);
}
```

5.2절의 주의 사항대로 버퍼를 `cdev_add()` 전에 모두 할당했고, 종료 함수는 시작 함수의 역순으로 정리한다. 중간에 실패하면 `goto`로 그때까지 한 일만 되돌린다. `err_buf`에 왔을 때 `i`는 할당에 성공한 버퍼 개수와 같으므로 `while (--i >= 0)`으로 그만큼만 해제한다. `register_chrdev_region()`이 실패한 경우에는 모든 버퍼를 할당한 뒤라 `i == device_minor_count`이다.

#### read와 write: 3단계

**코드: device_read**

```c
static ssize_t device_read(struct file *filp, char __user *buf,
                           size_t count, loff_t *f_pos)
{
    ssize_t rlen;
    int minor = iminor(file_inode(filp));          /* 몇 번 장치? */

    printk("devtest: device_read (minor = %d)\n", minor);
    rlen = my_buf[minor].wr - my_buf[minor].rd;    /* 아직 안 읽은 데이터 양 */
    if (rlen > count)
        rlen = count;                              /* 요청보다 많이 주지 않음 */
    if (copy_to_user(buf, my_buf[minor].buf + my_buf[minor].rd, rlen))
        return -EFAULT;
    my_buf[minor].rd += rlen;
    printk("devtest: read %zd bytes\n", rlen);
    return rlen;                                   /* 비어 있으면 0 */
}
```

> **[주의] 읽을 수 있는 양은 "쓴 위치 - 읽은 위치"**
>
> 읽을 길이를 `rlen = buf_size - my_buf[minor].rd;`로 계산하면 안 된다. 이렇게 하면 아직 아무것도 쓰지 않은 버퍼 뒷부분(kmalloc으로 받은 쓰레기 값)까지 읽혀서, 요구 사항 8번("버퍼가 비어 있으면 읽기 불가능")을 어기게 된다. 실제로 쓴 데이터는 `rd`부터 `wr` 앞까지이므로 `rlen = my_buf[minor].wr - my_buf[minor].rd;`가 맞다. 쓰기 쪽은 남은 공간이 `buf_size - wr`이므로 6.6절의 계산이 맞다.

**코드: device_write**

```c
static ssize_t device_write(struct file *filp, const char __user *buf,
                            size_t count, loff_t *f_pos)
{
    ssize_t wlen;
    int minor = iminor(file_inode(filp));

    printk("devtest: device_write (minor = %d)\n", minor);
    wlen = buf_size - my_buf[minor].wr;            /* 남은 공간 */
    if (wlen > count)
        wlen = count;
    if (copy_from_user(my_buf[minor].buf + my_buf[minor].wr, buf, wlen))
        return -EFAULT;
    my_buf[minor].wr += wlen;
    printk("devtest: wrote %zd bytes\n", wlen);
    return wlen;                                   /* 꽉 찼으면 0 */
}
```

> **[보충] Minor 번호를 얻는 두 가지 쓰기**
>
> read·write·ioctl은 인자로 inode를 받지 않으므로 file에서 찾아간다. `iminor(filp->f_path.dentry->d_inode)`처럼 dentry를 거쳐도 되지만, 커널은 같은 일을 하는 `file_inode(filp)`를 제공하므로 `iminor(file_inode(filp))`가 더 짧고 권장된다. 6.1절 그림의 file → dentry → inode 연결을 따라가는 것은 같다.

#### ioctl: 3단계

**코드: ioctl 번호 정의** [보충: 구현 예] (드라이버와 응용 프로그램이 함께 쓰는 헤더)

```c
#define MY_IOCTL_MAGIC                   'k'
#define MY_IOCTL_CMD_CLEAR_BUF           _IO(MY_IOCTL_MAGIC, 1)   /* I 1 */
#define MY_IOCTL_CMD_GET_FREE_BUF_SIZE   _IO(MY_IOCTL_MAGIC, 2)   /* I 2: 결과는 리턴 값으로 */
```

**코드: device_ioctl**

```c
static long device_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
    int ret = 0;
    int minor = iminor(file_inode(filp));

    printk("devtest: device_ioctl (minor = %d)\n", minor);
    switch (cmd) {
    case MY_IOCTL_CMD_CLEAR_BUF:                   /* 버퍼 초기화 */
        my_buf[minor].wr = 0;
        my_buf[minor].rd = 0;
        printk("devtest: MY_IOCTL_CMD_CLEAR_BUF\n");
        break;
    case MY_IOCTL_CMD_GET_FREE_BUF_SIZE:           /* 쓰기 가능한 바이트 수 */
        printk("devtest: MY_IOCTL_CMD_GET_FREE_BUF_SIZE\n");
        ret = buf_size - my_buf[minor].wr;         /* 양수 → ioctl()이 그대로 리턴 */
        break;
    default:
        printk("devtest: unknown command\n");
        ret = -EINVAL;                             /* 모르는 명령 */
        break;
    }
    return ret;
}

static const struct file_operations my_fops = {
    .owner          = THIS_MODULE,
    .open           = device_open,       /* 6.4절과 같음 */
    .release        = device_release,
    .read           = device_read,
    .write          = device_write,
    .unlocked_ioctl = device_ioctl,
};
```

초기화는 데이터를 실제로 지우지 않고 `wr`과 `rd`를 0으로 되돌리기만 한다. 위치가 0이 되면 남은 데이터는 "읽을 수 없는 영역"이 되고 다음 쓰기가 덮어쓰므로, 비어 있는 상태와 같다. 쓰기 가능한 바이트 수는 ioctl의 **리턴 값**으로 돌려준다(6.7절, 양수 리턴은 `ioctl()`이 그대로 리턴). 모르는 명령에 대해서는 `-ENOTTY`를 리턴하는 것이 관례이지만, `-EINVAL`도 흔히 쓰인다.

### 7.4 실행과 동작 확인

**실습 결과: 버퍼 크기 10바이트로 로딩하고 디바이스 파일 만들기 (예)**

```console
$ sudo insmod devtest.ko buf_size=10
$ for i in 0 1 2 3; do sudo mknod /dev/mydev$i c 120 $i; done
$ sudo chmod 666 /dev/mydev*
```

버퍼 크기 10바이트로 `/dev/mydev0`에 명령을 차례로 내리면 버퍼 상태는 다음과 같이 바뀐다. [보충: 요구 사항에서 계산한 예상 결과]

| 명령 | 드라이버 동작 | wr / rd 결과 | 응용 프로그램이 받는 값 |
|---|---|---|---|
| W 123456 | 남은 공간 10, 요청 6 → 6바이트 저장 | 6 / 0 | 6바이트 썼음 |
| I 2 | 쓰기 가능 = 10 - 6 | 6 / 0 | 4 |
| W 789012 | 남은 공간 4 → "7890"만 저장 | 10 / 0 | 4바이트 썼음 |
| W 5 | 남은 공간 0 → 쓰기 불가 | 10 / 0 | 0바이트 (꽉 참) |
| R 6 | 읽을 양 10, 요청 6 → "123456" | 10 / 6 | 6바이트 읽음 |
| R 6 | 읽을 양 4 → "7890" | 10 / 10 | 4바이트 읽음 |
| R 6 | 읽을 양 0 → 읽기 불가 | 10 / 10 | 0바이트 (비어 있음) |
| I 1 | wr, rd를 0으로 | 0 / 0 | 0 (성공) |
| I 2 | 쓰기 가능 = 10 - 0 | 0 / 0 | 10 |

다 읽은 뒤에도 `wr`은 10으로 남아 있으므로, 초기화(I 1)하기 전까지는 다시 쓸 수 없다. 이 드라이버는 "한 번 채우고, 다 읽고, 비우는" 단순한 버퍼다. 다른 Minor 번호의 장치(`/dev/mydev1` 등)는 버퍼가 따로이므로 서로 영향을 주지 않는다.

### 7.5 Minor 번호별로 다르게 동작시키기

이 실습에서는 모든 Minor 번호가 같은 동작(버퍼)을 하고 버퍼만 따로였다. 2.3절에서 본 것처럼 Minor 번호마다 아예 **다른 동작**을 시키려면, 함수 안에서 Minor 번호로 갈라 처리하면 된다. 메모리 장치 드라이버(Major 1)가 Minor 3이면 `/dev/null`, 9이면 `/dev/urandom`처럼 동작하는 것도 이 방식이다. 어느 경우든 유저 버퍼와는 copy 함수로 주고받고(6.5절), open에서 Minor 번호별로 다른 file_operations를 `filp->f_op`에 넣어 줄 수도 있다.

![[그림 21] Minor 번호에 따라 드라이버 함수 안에서 동작을 나누는 방법](images/fig21.png)

*[그림 21] Minor 번호에 따라 드라이버 함수 안에서 동작을 나누는 방법*

**코드: Minor 번호별로 동작 나누기**

```c
static ssize_t device_read(struct file *filp, char __user *buf,
                           size_t count, loff_t *f_pos)
{
    int minor = iminor(file_inode(filp));

    if (minor == 0) {
        /* 동작 A: 예) 센서 값 읽기 */
    } else if (minor == 1) {
        /* 동작 B: 예) 장치 상태 읽기 */
    } else {
        /* 동작 C */
    }
    /* 어느 경우든 유저 버퍼와는 copy_to_user()로 주고받는다 */
}
```

---

## 부록 A 핵심 명령어·커널 함수 모음

### A.1 명령어

| 명령어 | 하는 일 | 본문 |
|---|---|---|
| `ls /dev`, `ls -l /dev/장치` | 디바이스 파일 목록, 종류와 Major·Minor 번호 보기 | 2.1 |
| `sudo mknod 파일 c\|b Major Minor` | 디바이스 파일 만들기 | 2.2 |
| `cat /proc/devices` | 등록된 Major 번호와 드라이버 이름 보기 | 2.3, 4.1 |
| `sudo insmod devtest.ko 이름=값` | 드라이버 로딩(모듈 파라미터 지정) | 5.3, 7.4 |
| `sudo rmmod devtest` | 드라이버 언로딩 | 5.3 |
| `dmesg \| tail` | 드라이버의 printk 출력 확인 | 6.4 |

### A.2 제작 단계별 커널 함수·매크로

| 단계 | 이름 | 의미 | 본문 |
|---|---|---|---|
| 번호 | `MKDEV`, `MAJOR`, `MINOR` | 디바이스 번호 만들기·분리 | 3.3 |
| 번호 | `iminor()`, `imajor()`, `file_inode()` | inode에서 Minor·Major 번호, file에서 inode 얻기 | 3.2, 7.3 |
| ① 번호 등록 | `register_chrdev_region()`, `alloc_chrdev_region()` | 고정 / 자동 Major로 번호 범위 등록 | 4.1 |
| ① 번호 반납 | `unregister_chrdev_region()` | 번호 범위 반납 | 4.1 |
| ② cdev | `cdev_alloc()`, `cdev_init()` | cdev 동적 할당 / 변수 초기화와 ops 연결 | 5.2 |
| ② cdev | `cdev_add()`, `cdev_del()` | 문자 디바이스 등록 / 해제 | 5.2 |
| ①+② 한 번에 | `register_chrdev()`, `unregister_chrdev()` | 전통적인 등록·해제 (Minor 0~255 고정) | 5.4 |
| ③ 함수 | `.open`, `.release`, `.read`, `.write`, `.unlocked_ioctl` | file_operations의 칸 | 6.3 |
| ③ 복사 | `copy_to_user()`, `copy_from_user()` | 커널 → 유저 / 유저 → 커널 복사 (못 한 바이트 수 리턴) | 6.5, 6.6 |
| ③ ioctl | `_IO`, `_IOR`, `_IOW`, `_IOWR` | ioctl 번호 만들기 (방향은 응용 프로그램 기준) | 6.8 |

---

## 부록 B 용어 사전

| 용어 | 뜻 | 본문 |
|---|---|---|
| cdev | 문자 디바이스의 핵심 구조체. 번호 범위(dev·count)와 함수표(ops)를 이음 | 5.1 |
| dev_t | Major(12비트)와 Minor(20비트)를 합친 32비트 디바이스 번호 타입 | 3.3 |
| file_operations | 시스템 콜마다 호출할 드라이버 함수를 적은 함수표 | 6.3 |
| i_rdev | 디바이스 파일의 inode에 저장된 디바이스 번호 | 3.2 |
| ioctl | read·write로 표현하기 어려운 장치 제어용 시스템 콜 | 6.7 |
| ioctl 번호 | dir·size·type·nr로 구성된 32비트 명령 번호 | 6.8 |
| Major 번호 | 디바이스 드라이버의 고유 번호 | 2.3 |
| Minor 번호 | 드라이버가 제어하는 개별 장치 번호 | 2.3 |
| private_data | file 구조체에서 드라이버가 자유롭게 쓰는 포인터 | 6.2 |
| THIS_MODULE | 빌드 중인 모듈 자신(\_\_this_module)의 주소 | 5.1 |
| \_\_user | 유저 공간 주소임을 표시하는 정적 분석용 표시 | 6.3 |
| 네트워크 인터페이스 드라이버 | 패킷 단위로 네트워크 장치를 제어하는 드라이버 | 1.1 |
| 디바이스 파일 | 드라이버와 연결할 번호를 담은 특수 파일(/dev 아래) | 2장 |
| 매직 번호(type) | 드라이버마다 정하는 ioctl 번호의 구분 코드 | 6.8 |
| 문자 디바이스 | 바이트 흐름으로 순서대로 읽고 쓰는 장치 | 1.1 |
| 블록 디바이스 | 블록 단위로 위치를 골라 읽고 쓰는 저장 장치 | 1.1 |
| 패킷 | 헤더를 붙여 나눈 네트워크 전송 단위 | 1.1 |
| swap out / swap in | 물리 메모리의 페이지를 디스크로 내보내기 / 다시 읽어 오기 | 6.5 |
| 연결 지도 | 디바이스 파일 쪽과 드라이버 쪽 고리를 그린 이 문서의 그림 | 3.4 |
