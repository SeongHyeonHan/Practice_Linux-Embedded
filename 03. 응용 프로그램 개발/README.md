# 3과. 응용 프로그램 개발


### 툴체인?
* 소스코드를 타깃 보드에서 실행될 수 있는 바이너리 코드로 만드는 도구들의 묶음
* 순서 : Build(툴체인 자체를 만든 컴퓨터) -> Host(툴체인이 실행되는 컴퓨터) -> Target(툴체인으로 만든 프로그램이 실행되는 컴퓨터)
* 종류 : native(빌드기기와 실행기기가 동일) / cross(빌드기기와 실행기기가 다름)

### GNU 툴체인
* 실행 파일을 만드는데 필요한 툴들의 집합
 - `Linux`는 `GNU` 프로젝트에서 만든 `GNU 툴체인`을 사용
 
**GNU 툴체인의 주요 구성 요소**
* `GNU Binary Utilities` : 어셈블러, 링커 등의 프로그래밍 툴들의 모음
* `GNU Compiler Collection (GCC)` : 선행처리기, 컴파일러 등의 모음
* `GNU C 라이브러리 (glibc)` : 응용 프로그램과 커널 간 인터페이스를 제공하는 API
* `GNU make` : 빌드 자동화 유틸리티

**GNU 툴체인을 이용한 빌드 과정**
* `선행처리(preprocess)` : `cpp` : `#include` `#define` 등 처리 : `.c` -> `.i`
* `컴파일(compile)` : `cc1` : 어셈블리어 파일 생성 : `.i` -> `.s`
* `어셈블(assemble)` : `as` : 오브젝트 파일 생성 : `.s` -> `.o`
* `링크(link)` : `ld` : `elf`형식의 실행 파일 생성 `.o` -> 실행 파일
* `gcc` 명령은 위 과정을 관리

**cross 툴체인**
* `native` : 빌드하는 기기와 실행하는 기기가 동일
  - `Build : PC -> Run : PC` 등
* `cross` : 빌드하는 기기와 실행하는 기기가 다름
  - `Build : PC -> Run : Board` 등

**cross 툴체인 선택**
* 누군가가 이미 빌드한 툴체인 사용
  - 현재 환경을 지원하도록 설정이 되어 있어야 함
* `Buildroot` `Yocto` 등의 빌드 시스템을 사용
* 직접 빌드
  - crosstool-NG 프로그램 사용 / 각각의 구성 요소를 직접 빌드
  
---

**실습 : raspberryPi GNU gcc compile**
* `aarch64-linux-gnu-gcc func.c main.c`
* `ls .`
  - -> a.out  func.c  main.c
* `./a.out`
  - -> `main: Hello!` `func: Hello!`

---

**gcc 명령 옵션**
* `-E` : **선행 처리**까지 진행
* `-S` : **컴파일**까지 진행
* `-c` : **어셈블**까지 진행
* 미사용 : **링크**까지 진행
* `-o` : 결과물들의 이름을 지정
* `save-temps` : 중간에 생성되는 임시 파일을 삭제하지 않음
* `-Wall` : 경고 표시용

---

**GNU make**
* `make` : 빌드 자동화 유틸리티
  - 프로그램의 기능과 구조가 복잡해 실행파일을 만드는 절차가 복잡할 때 사용
  -  파일에 대해서만 컴파일이 변경된 적용
* `Makefile` : `make` 유틸리티의 동작 방법을 기술한 파일
  - `Makefile` `makefile` `GNUmakefile`등 정해진 이름만 가능
  - `-f` : 사용할 **makefile**의 이름을 지정
  - `target` `의존 파일` `명령이 포함된 규칙`으로 구성

---

**Make 동작 분석**
* **Makefile**
```bash
  all: hello # <- target : hello실행 후 이 명령 실행
    @echo "build finished!" # <- 수행할 명령
  hello: main.o func.o # <- hello가 main.o func.o보다 이전에 생성되었으면 명령 실행
    aarch64-linux-gnu-gcc -o hello main.o func.o
  main.o: main.c # <- main.o가 main.c보다 이전에 생성되었으면 명령 실행
    aarch64-linux-gnu-ncc -c main.c
  func.o: func.c # <- func.o가 func.c보다 이전에 생성되었으면 명령 실행
    aarch64-linux-gnu-ncc -c func.c
  clean: # <- 의존 파일이 없으므로 무조건 명령 수행
    @rm -f hello main.o func.o
    @echo "clean finished!"
```
 - **규칙이 실행되지 않는 조건**
   * `target`과 `의존 파일`이 모두 실제 파일이고 `target`이 가장 최신인 파일인 경우
     * -> 이 경우를 제외한 모든 경우 규칙은 실행된다
     * -> 레이블 존재시 무조건 진행
     * -> 의존 파일 없을 시 무존건 진행
   * **실행 과정**
     - -> `make`명령 실행
     - -> 첫 번째 규칙 `all: hello` 실행
     - -> `hello`파일이 없으므로 의존 파일인 `main.o` `func.o`로 `hello`파일 생성 시도
     - -> `main.o` `func.o`파일이 없으므로 각각 `main.o`와 'func.o` 규칙 실행
     - -> `main.o`와 `func.c` 규칙 실행하기 전 의존 파일이 없는 `clean`규칙 실행
     - -> 각 규칙의 의존 파일인 `main.c` `func.c`를 가지고 각 규칙`main.c` `func.c`의 명령인`aarch64-linux-gnu-gcc -c {func.c, main.c}`실행
     - -> `main.o` `func.o` 생성
     - -> `main.o` `func.o`가 생성되었으므로 두 파일을 가지고 규칙`hello`의 명령인`aarch64-linux-gnu-gcc -o hello main.c func.c`실행
     - -> `hello`규칙이 완료 되었으므로 다음 규칙인 `all: hello`의 명령`@echo "build finished!"`실행
     - -> 명령 앞에 `@`를 붙이면 실행과정은 보여주지 않음
     - -> make만 실행 시 첫번 째 명령만 실행



---

**Makefile macro**
  * `macro`사용 시 환경에 맞게 **Makefile**을 수정하기 편해진다.
  
  - **사용자 정의 매크로**
    * 정의 : `name=value`
    * 사용 : `$(name)`
  
  - **내장매크로**
    * `$@` : 현재 타겟의 이름
    * `$*` : 현재 타겟에서 확장자를 제외한 이름
    * `$<` : 현재 의존 파일들 중 첫 번째 이름
    * `$?` : 현재 타겟보다 최근에 변경된 의존 파일들의 이름
    * `$^` : 현재 모든 의존파일들
    * `%` : 동일한 패턴을 나타내는 기호

---

**라이브러리**
* **정적 라이브러리**
  * **컴파일** 시 링크가 이루어 진다.
  * 라이브러리가 실행 파일에 포함된다.
  * 프로그램 사이즈가 커진다
* **공유 라이브러리**
  * **런타임** 시 링크가 이루어 진다.
  * 프로그램 사이즈가 작아지고 메모리 효율성이 높아진다.

* 라이브러리 이름은 `lib`로 시작해야 한다.
  * 정적 라이브러리 : `lib{}.a`
  * 동적 라이브러리 : `lib[].so` <- `Linux`에서 디폴트
    
---

**정적 라이브러리 도구**
* `ar` : 아카이브를 생성, 수정, 추출한다.
  - `c` : 아카이브 생성
  - `r` : 아카이브에 파일 추가
  - `v` : verbose
* `nm` : object file, library, 실행 파일에 포함된 심볼들을 출력

**정적 라이브러리 생성 실습**
```bash
cd lib
aarch64-linux-gnu-gcc -c plus.c minus.c # .o 파일 생성
aarch64-linux-gnu-ar crv libmycal.a plus.o minus.o # aarch64-linux-gnu-ar crv 명령어로 정적 라이브러리 생성
```
- -> **a - plus.o**
- -> **a - minus.o**
```bash
aarch64-linux-gnu-nm libmycal.a #nm : .o파일, library, 실행 파일에 포함된 심볼 출력
```
- -> **plus.o**
- -> **0000000000000000 T plus**
- -> **0000000000000000 T minus**
```bash
aarch64-linux-gnu-gcc -o mycalStatic1 main.c lib/libmycal.a
aarch64-linux-gnu-gcc -o mycalStatic1 main.c -Llib -lmycal.a # `-L` : 파일을 찾을 라이브러리 (여기선 lib), `-l` : libmycal.so 사용하고 없으면 libmycal.a 사용 (.so파일이 LinuxOS의 디폴트 파일)

aarch64-linux-gnu-gcc -o mycalStatic1 main.c -Llib -lmycal.a --static # --static : 공유 라이브러리를 전혀 사용하지 않음 - 기존의 공유 라이브러리로 처리했던 기본 라이브러리들은 모두 실행 파일에 포함하여 컴파일함

ls -l
-rwxr-xr-x 1 willtek willtek 70656 Dex 23 10:47 mycalStatic1
-rwxr-xr-x 1 willtek willtek 70656 Dex 23 10:48 mycalStatic2
-rwxr-xr-x 1 willtek willtek 702944 Dex 23 10:49 mycalStatic3 # mycalStatic3의 byte수가 나머지 두 파일에 비해 크다 -> 공유 라이브러리로 사용했던 기본 라이브러리를 모두 실행 파일에 포함했다

```


---

**과제1. EX03-05의 Makefile을 분석 후 아래와 같이 동작하도록 수정하시오**
* **1. make lib # 라이브러리만 빌드 -> libmycal.a만 생성**
* **2. make app # 어플리케이션만 빌드 -> 이미 만들어진 libmycal.a와 main.c를 이용하여 mycalStatic2를 생성**
* **3. make all # 라이브러리와 어플리케이션을 모두 빌드 -> libmycal.a를 생성하고, main.c와 결합하여 mycalStatic2를 생성**

**Makefile 분석**
```bash
TARGET = mycalStatic1 #<- TARGET 변수에 mycalStatic1 대입
OBJS = main.o #<- OBJS 변수에 main.o 대입
LIB_DIR = lib #<- LIB_DIR 변수에 lib 대입
LIB_TARGET = $(LIB_DIR)/libmycal.a #<- LIB_TARGET 변수에 lib/libmycal.a 대입
LIB_OBJS = $(LIB_DIR)/plus.o $(LIB_DIR)/minus.o #<- LIB_OBJS 변수에 lib/plus.o, lib/minus.o 대입
CC = aarch64-linux-gnu-gcc #<- CC 변수에 aarch64-linux-gnu-gcc 대입
AR = aarch64-linux-gnu-ar #<- AR 변수에 aarch64-lunux-gnu-ar 대입
CFLAGS = -c #<- CFLAGS 변수에 -c 대입

all: $(TARGET) #all : mycalStatic1
	 @echo "build finished!"

$(TARGET): $(OBJS) $(LIB_TARGET) #mycalStatic1: main.o lib/libmycal.a
	 $(CC) -o $@ $^ #aarch64-linux-gnu-gcc -o mycalStatic1 main.o lib/libmycal.a

$(LIB_TARGET): $(LIB_OBJS) #lib/libmycal.a: lib/plus.o lib/minus.o
	 $(AR) crv $@ $^ #aarch64-linux-gnu-ar crv lib/libmycal.a lib/plus.o lib/minus.o

%.o: %.c # %는 패턴으로 여기서는 plus와 minus
	 $(CC) $(CFLAGS) -o $@ $<  #aarch64-linux-gnu-gcc -c -o {plus.o or minus.o} {plus.c or minus.c}

clean:
	 @rm -f $(TARGET) $(OBJS) $(LIB_TARGET) $(LIB_OBJS)` ( = `@rm -f mycalSstatic1 main.o lib/libmycal lib/plus.o lib/minus.o lib/plus.c lib/minus.c` )
	 @echo "clean finished!"`
```	 

* **1. make lib # 라이브러리만 빌드 -> libmycal.a만 생성**
* **2. make app # 어플리케이션만 빌드 -> 이미 만들어진 libmycal.a와 main.c를 이용하여 mycalStatic2를 생성**
* **3. make all # 라이브러리와 어플리케이션을 모두 빌드 -> libmycal.a를 생성하고, main.c와 결합하여 mycalStatic2를 생성**
```bash
TARGET = mycalStatic1
TARGET2 = mycalStatic2
OBJS = main.o
LIB_DIR = lib
LIB_TARGET = $(LIB_DIR)/libmycal.a
LIB_OBJS = $(LIB_DIR)/plus.o $(LIB_DIR)/minus.o
CC = aarch64-linux-gnu-gcc
AR = aarch64-linux-gnu-ar
CFLAGS = -c

all: lib app
	@echo "build finished!"

app: $(LIB_TARGET) $(OBJS)
	$(AR) crv $(TARGET2) $^


lib: $(LIB_OBJS)
	$(AR) crv $(LIB_TARGET) $^
	
%.o: %.c
	$(CC) $(CFLAGS) -o $@ $< 

clean:
	@rm -f $(TARGET) $(OBJS) $(LIB_TARGET) $(LIB_OBJS)
	@echo "clean finished!"
```

---

### 공유 라이브러리 도구

* `-fPIC` :
  * 위치 독립 코드(PIC) 생성 시 사용하는 옵션
  * 메모리의 어떤 위치에 있더라도 실행 가능한 코드를 생성함
  * 공유 라이브러리로 사용하려면 필수적으로 필요한 옵션
* `-shared` : 공유 라이브러리를 만들라는 옵션
* `-Wl` : 이후 콤마로 표시된 내용을 링커에게 전달
* `-soname` : 라이브러리에 대한 soname을 지정함
  * 명령 입력 시 띄어쓰기 하면 안 되고 콤마 `","`로 구분

### 공유 라이브러리

* **파일 형식 : 원본 파일 | soname 파일 | 링크 파일**
* **이름 형식 : `lib{name}.so.{Major}.{Minor}` | `lib{name}.so.{Major}` | `lib{name}.so`**
* **이름 예시 : `libmycal.so.1.2` | `libmycal.so.1` | `libmycal.so`**

---

### 공유 라이브러리 예제

* `./` : `EX05-06_lib-shared`
* `aarch64-linux-gnu-gcc -c -fPIC plus.c minus.c` : 위치 독립적인 object 파일 생성
* `aarch64-linux-gnu-gcc -shared -Wl,-soname,libmycal.so.1 -o libmycal.so.1.2 plus.o minus.o` : `soname` 파일이 `libmycal.so.1`인 원본 파일 `libmycal.so.1.2` 생성
* `ln -s libmycal.so.1.2 libmycal.so.1` : `soname` 파일을 심볼릭 링크로 생성
* `ln -s libmycal.so.1.2 libmycal.so` : 링크 파일을 심볼릭 링크로 생성
* `cd ..`
* `aarch64-linux-gnu-gcc -o mycalDynamic main.c -Llib -lmycal`
* `./mycalDynamic` → error

* **응용 프로그램과 공유 라이브러리**
  * 원본 파일 : `libmycal.so.1.2`
  * 링크 파일 : `libmycal.so` ← `gcc` 빌드 시 참조 (링크 파일이지만 원본 파일이 참조됨)
  * 응용 프로그램 : `mycalDynamic`
  * soname 파일 : `libmycal.so.1` ← `runtime` 시 참조 (`soname` 파일이지만 원본 파일이 참조됨)

* **error 해결**
  * **`LD_LIBRARY_PATH`에 경로 추가**
    1. `mkdir /home/willtek/work/lib` : `lib` dir을 `work` dir에 생성
	2. `cp -a lib/libmycal* /home/willtek/work/lib` : `/home/willtek/work/lib`에 `lib/libmycal*` 복사
    3. `LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/home/willtek/work/lib`
        * 현재 `LD_LIBRARY_PATH`에 `/home/willtek/work/lib` 내용 작성한 후 대입
		* `export LD_LIBRARY_PATH` : `LD_LIBRARY_PATH`를 내보내기 변수로 설정
  * **디폴트 경로(`/lib`, `/usr/lib`)에 공유 라이브러리 복사 및 설정**
    * `sudo cp -a lib/libmycal* /lib` : `/lib`에 `lib/libmycal*` 복사
    * **`/etc/ld.so.conf` 파일에 `/home/willtek/work/lib` 작성 후 `ldconfig` 명령**
      * `vi` 혹은 편집기를 이용해 `/etc/ld.so.conf` 열기
      * `/home/willtek/work/lib` 작성
      * `ldconfig` 명령
      * `vi` 사용법 : `sudo vi /etc/ld.so.conf` → 키보드에서 `i` 눌러 `insert` 모드 진입 → 내용 수정 후 `ESC` → `:wq` + `Enter`
