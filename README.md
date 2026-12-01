# Embedded Linux

Raspberry Pi 기반 임베디드 리눅스 학습 노트입니다.

## 목차

| 과 | 주제 | 파일 |
|:-:|---|---|
| 1과 | Linux Command | [01. 리눅스 명령어](./01.%20리눅스%20명령어/README.md) |
| 2과 | Shell Script | [02. 쉘 스크립트](./02.%20쉘%20스크립트/README.md) |
| 3과 | 응용 프로그램 개발 | [03. 응용 프로그램 개발](./03.%20응용%20프로그램%20개발/README.md) |
| 4과 | 파일 입출력 | [04. 파일입출력](./04.%20파일입출력/README.md) |
| 5과 | 프로세스 | [05. 프로세스](./05.%20프로세스/README.md) |
| 6과 | 프로세스 | [06. 시그널](./06.%20시그널/README.md) |
| 7과 | 프로세스 | [07. 스레드](./07.%20스레드/README.md) |

---

### [1과. Linux Command](./01.%20리눅스%20명령어/README.md)
- 명령 프롬프트 구조, `man` 매뉴얼
- [1. Linux 기본 명령](./01.%20리눅스%20명령어/README.md#1-linux-기본-명령) : Directory 관리, 파일 관리, 텍스트 파일 보기
- [2. 사용자와 그룹](./01.%20리눅스%20명령어/README.md#2-사용자와-그룹) : UID / GID, 주 그룹과 보조 그룹
- [3. 파일 접근 권한](./01.%20리눅스%20명령어/README.md#3-파일-접근-권한) : `chmod`, `umask`, `grep`, Redirection과 Pipe, `glob` 문자

### [2과. Shell Script](./02.%20쉘%20스크립트/README.md)
- Shell script 작성 및 실행
- 변수, Quoting, Escaping
- 변수 내보내기 (`export`), 지역 변수와 환경 변수, 특수 변수
- 명령 치환 (`$(...)`)

### [3과. 응용 프로그램 개발](./03.%20응용%20프로그램%20개발/README.md)
- [GNU 툴체인](./03.%20응용%20프로그램%20개발/README.md#gnu-툴체인) : 빌드 과정, cross 툴체인, `gcc` 옵션
- GNU make : Makefile 동작 분석, 매크로
- 정적 라이브러리 : `ar`, `nm`, Makefile 과제
- [공유 라이브러리](./03.%20응용%20프로그램%20개발/README.md#공유-라이브러리) : `-fPIC`, soname, `LD_LIBRARY_PATH`, `ldconfig`

### [4과. 파일 입출력](./04.%20파일입출력/README.md)
- [저수준 파일 입출력](./04.%20파일입출력/README.md#저수준-파일-입출력) : 파일 식별자, `open` / `read` / `write` / `close`
- [고수준 파일 입출력](./04.%20파일입출력/README.md#고수준-파일-입출력) : `fopen` mode, `fread` / `fwrite`, `feof` / `ferror`
- `size_t` vs `ssize_t` 리턴 타입 비교

### [5과. 프로세스](./05.%20프로세스/README.md)
- [프로세스란?](./05.%20프로세스/README.md#1-프로세스란) : 프로그램과 프로세스의 차이
- [리눅스의 멀티 태스킹](./05.%20프로세스/README.md#2-리눅스의-멀티-태스킹) : PID / PPID, `ps -ef`
- [가상 메모리와 물리 메모리](./05.%20프로세스/README.md#가상-메모리와-물리-메모리) : MMU, 페이지 테이블
- [프로세스 주소 공간](./05.%20프로세스/README.md#프로세스의-유저-공간-정보와-프로세스-주소-공간) : `/proc/PID/maps`, 세그먼트, 공유 라이브러리, ASLR
