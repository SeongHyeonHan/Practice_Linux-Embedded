# 5과. 프로세스

### 1. 프로세스란?

> **프로세스는 실행 중인 프로그램이다**

| 구분 | 프로그램 (Program) | 프로세스 (Process) |
|---|---|---|
| 정의 | 디스크에 저장되어 있는 실행 가능한 파일 | 프로그램을 실행한 것, 메모리 생성 및 적재 |
| 구성 | 코드 + 수행에 필요한 자료 | 코드 + 자료 + CPU 등 실행에 필요한 여러 자원 |
| 성격 | **수동적**인 존재 | **동적**인 존재 |

- 프로그램은 단지 디스크에 저장되어 있는 실행 가능한 파일이며, 그 자체로는 아무 일도 하지 않습니다.
- 이러한 프로그램을 실행하면 CPU 자원을 비롯하여 실행에 필요한 여러 자원을 가지는 동적인 존재가 되는데, 이를 **프로세스**라고 합니다.
- 같은 프로그램을 여러 번 실행하면 각각 별개의 프로세스가 됩니다.

---

### 2. 리눅스의 멀티 태스킹

리눅스는 **멀티 태스킹 운영체제**이므로 동시에 여러 개의 프로세스가 실행됩니다.

- `ps` 명령을 이용하면 프로세스 목록을 볼 수 있습니다.
- 각 프로세스는 다음 두 ID를 가집니다.
  - **PID** (Process ID): 프로세스 자신의 고유 번호
  - **PPID** (Parent Process ID): 자신을 생성한 부모 프로세스의 ID

#### `ps -ef` 실행 예시

```bash
$ ps -ef
UID          PID    PPID  C STIME TTY          TIME CMD
root           1       0  0 09:55 ?        00:00:00 /sbin/init splash
root           2       0  0 09:55 ?        00:00:00 [kthreadd]
root           3       2  0 09:55 ?        00:00:00 [pool_workqueue_release]
...
willtek     3406    2539  0 16:01 pts/0    00:00:00 ps -ef
```

> `-e`: 모든 프로세스 출력(everything), `-f`: 상세 정보(full format) 출력
> PID 1번은 리눅스 실행 시 최초로 실행되는 프로세스이고 무조건 있어야 한다.
> [] 로 묶여져 있는 것은 kernal thread / Kernal은 PPID 0

#### 출력 항목 설명

| 항목 | 의미 |
|---|---|
| UID | 프로세스를 실행한 사용자 |
| PID | 프로세스 ID |
| PPID | 부모 프로세스 ID |
| C | CPU 사용률 |
| STIME | 프로세스 시작 시각 |
| TTY | 연결된 터미널 (`?`는 터미널이 없는 프로세스) |
| TIME | 누적 CPU 사용 시간 |
| CMD | 실행된 명령어 |

---

### 가상 메모리와 물리 메모리

> **CPU가 가상 메모리를 액세스하면 MMU에 의해 물리 메모리가 액세스된다**
- 가상 메모리, MMU, 물리 메모리의 구조는 아키텍처, 시스템 등에 따라 달라집니다.

---

#### 1. 전체 구조

<img width="1266" height="715" alt="image" src="https://github.com/user-attachments/assets/6adf07ec-f071-4a1e-95fc-e4ebb2fc3ff1" />

---

#### 2. 구성 요소

| 구성 요소 | 설명 |
|---|---|
| **CPU** | 프로그램을 실행하며 **가상 주소**로 메모리에 접근 |
| **가상 메모리** | 프로세스가 보는 논리적인 메모리 공간으로, **유저 공간**과 **커널 공간**으로 나뉨 |
| **MMU** (Memory Management Unit) | 가상 주소를 **물리 주소로 변환**하는 하드웨어 장치 |
| **페이지 테이블** | 가상 주소와 물리 주소의 **대응 관계**를 기록한 표로, MMU가 변환할 때 참조 |
| **물리 메모리** | 실제 하드웨어 주소 공간으로 RAM, ROM, 주변 장치 등이 배치됨 |

##### 가상 메모리 영역

| 영역 | 설명 |
|---|---|
| 유저 공간 | 사용자 프로그램(코드, 데이터, 힙, 스택 등)이 사용하는 영역 |
| 커널 공간 | 운영체제 커널이 사용하는 영역으로, 사용자 프로그램은 직접 접근할 수 없음 (시스템 콜을 통해서만 접근) |

##### 물리 메모리 영역

| 영역 | 설명 |
|---|---|
| RAM | 프로그램과 데이터가 실제로 올라가는 주 메모리 |
| ROM | 부트 코드 등 읽기 전용 데이터가 저장된 영역 |
| 주변 장치 | 장치 레지스터가 메모리 주소에 매핑된 영역 (Memory-Mapped I/O) |

---

#### 3. 메모리 접근 흐름

1. CPU가 **가상 주소**로 메모리 접근을 요청합니다.
2. MMU가 현재 로딩된 **페이지 테이블**을 참조합니다.
3. 가상 주소를 **물리 주소로 변환**합니다.
4. 변환된 주소로 **물리 메모리**(RAM, ROM, 주변 장치)에 접근합니다.

---

#### 4. 페이지 테이블과 프로세스

> ☑ **페이지 테이블은 프로세스마다 존재한다**

- CPU가 프로세스를 1 → 2 → 5 순으로 실행하면, 페이지 테이블도 1 → 2 → 5 순으로 MMU에 로딩되어야 합니다.
- 예를 들어, CPU가 1번 프로세스를 실행할 때는 먼저 **1번 프로세스용 페이지 테이블**이 MMU에 로딩되어야 합니다.

| 실행 순서 | 실행 중인 프로세스 | MMU에 로딩된 페이지 테이블 |
|:-:|:-:|:-:|
| 1 | 프로세스 1 | 1번 페이지 테이블 |
| 2 | 프로세스 2 | 2번 페이지 테이블 |
| 3 | 프로세스 5 | 5번 페이지 테이블 |

> 💡 **왜 이렇게 할까?** 각 프로세스는 자신만의 페이지 테이블을 가지므로, 서로 다른 프로세스가 **같은 가상 주소**를 사용해도 **서로 다른 물리 주소**로 변환됩니다. 따라서 프로세스끼리 메모리가 분리되어 서로의 영역을 침범할 수 없습니다. 이처럼 프로세스가 바뀔 때 페이지 테이블도 함께 교체하는 작업은 **문맥 교환(Context Switching)** 과정의 일부입니다.

### 프로세스의 유저 공간 정보와 프로세스 주소 공간

> **프로세스 주소 공간 = 가상 메모리**
> 프로세스 주소 공간(유저 공간 + 커널 공간)은 프로세스마다 별도로 존재합니다.

---

#### 1. `/proc` 디렉터리

> `/proc`는 **커널에 있는 자료구조와 연결된 디렉터리**이다

- 디스크에 저장된 파일이 아니라, 파일을 읽는 순간 커널이 내부 정보를 텍스트로 만들어 보여주는 **가상 파일 시스템**(procfs)입니다.
- 실행 중인 프로세스마다 `/proc/PID/` 디렉터리가 생기고, 그 안의 `maps` 파일이 해당 프로세스의 유저 공간 배치를 보여줍니다.
- 자기 자신의 정보는 `/proc/self/maps`로 확인할 수 있습니다.

---

#### 2. `maps` 출력 형식

```
순서: start-end            perm  offset    major:minor  inode  file
      555611140000-555611154000  r-xp  00000000  b3:02        46115  /usr/lib/systemd/systemd
```

| 항목 | 예시 | 설명 |
|---|---|---|
| start-end | `555611140000-555611154000` | **가상 메모리 주소** 범위 |
| perm | `r-xp` | 접근 권한 (`r` 읽기, `w` 쓰기, `x` 실행, `p` private, `s` shared) |
| offset | `00000000` | 매핑된 파일 안에서 이 영역이 시작하는 위치 |
| major:minor | `b3:02` | 파일이 저장된 장치 번호 (16진수) |
| inode | `46115` | 파일의 inode 번호 (같은 값이면 같은 파일) |
| file | `/usr/lib/systemd/systemd` | 매핑된 파일 또는 `[heap]`, `[stack]` 같은 영역 이름 |

> 💡 `b3:02`는 10진수로 `179:2`이며, 라즈베리파이에서는 SD 카드의 두 번째 파티션(`/dev/mmcblk0p2`, 루트 파일 시스템)을 뜻합니다. `[heap]`, `[stack]`처럼 파일과 연결되지 않은 영역은 `00:00`, inode `0`으로 표시됩니다.

---

#### 3. `maps` 출력 → 세그먼트 대응

**권한(perm)을 보면 세그먼트를 구분할 수 있습니다.**

| 권한 | 세그먼트 | 저장 내용 |
|:-:|:-:|---|
| `r-xp` | **CODE** | 실행할 기계어 코드 |
| `r--p` | **RO** (Read Only) | 상수, 문자열 리터럴 등 |
| `rw-p` (파일 매핑) | **RW** (Read Write) | 전역 변수, static 변수 |
| `rw-p` `[heap]` | **HEAP** | `malloc()` 등으로 동적 할당한 메모리 |
| `rw-p` `[stack]` | **STACK** | 지역 변수, 함수 인자, 리턴 주소 |
| `---p` | (그림에서 생략) | 접근 불가 보호 영역 |

##### 1번 프로세스 (systemd)

| `maps` 시작 주소 | 권한 | 파일 | 97쪽 그림 |
|---|:-:|---|---|
| `0x555611140000` | `r-xp` | systemd | 메인 프로그램 **CODE** |
| `0x55561116c000` | `r--p` | systemd | 메인 프로그램 **RO** |
| `0x555611170000` | `rw-p` | systemd | 메인 프로그램 **RW** |
| `0x55564188c000` | `rw-p` | `[heap]` | **HEAP** |
| `0x7ffec6f10000` | `r-xp` | libc.so.6 | 공유 라이브러리 **CODE** |
| `0x7ffec7098000` | `---p` | libc.so.6 | (생략) |
| `0x7ffec70ac000` | `r--p` | libc.so.6 | 공유 라이브러리 **RO** |
| `0x7ffec70b0000` | `rw-p` | libc.so.6 | 공유 라이브러리 **RW** |
| `0x7fffcff34000` | `rw-p` | `[stack]` | **STACK** |

##### 2539번 프로세스 (bash)

| `maps` 시작 주소 | 권한 | 파일 | 97쪽 그림 |
|---|:-:|---|---|
| `0x5555a1960000` | `r-xp` | bash | 메인 프로그램 **CODE** |
| `0x5555a1aa8000` | `r--p` | bash | 메인 프로그램 **RO** |
| `0x5555a1ab0000` | `rw-p` | bash | 메인 프로그램 **RW** |
| `0x5555a3324000` | `rw-p` | `[heap]` | **HEAP** |
| `0x7fff25ef0000` | `r-xp` | libc.so.6 | 공유 라이브러리 **CODE** |
| `0x7fff26078000` | `---p` | libc.so.6 | (생략) |
| `0x7fff2608c000` | `r--p` | libc.so.6 | 공유 라이브러리 **RO** |
| `0x7fff26090000` | `rw-p` | libc.so.6 | 공유 라이브러리 **RW** |
| `0x7fffeff64000` | `rw-p` | `[stack]` | **STACK** |

---

#### 4. 프로세스 주소 공간 구조

<img width="1284" height="844" alt="image" src="https://github.com/user-attachments/assets/a78c75cd-5e40-4309-ac40-6460568bf155" />

- 위쪽이 낮은 주소, 아래쪽이 높은 주소입니다. `maps`도 낮은 주소부터 출력합니다.
- 일반적으로 **HEAP은 높은 주소 방향으로**, **STACK은 낮은 주소 방향으로** 자라며, 그 사이의 빈 공간에 공유 라이브러리 등이 배치됩니다.

---

#### 5. 핵심 내용

##### ① CODE, RO, RW 등의 블록을 세그먼트라고 한다

- 실행 파일(ELF)은 성격별로 영역이 나뉘어 있고, 실행 시 각 영역이 권한에 맞게 메모리에 매핑됩니다.
- `maps`에서 같은 파일(같은 inode)이 여러 줄로 나오는 이유가 바로 이것입니다. systemd는 inode `46115` 하나가 CODE, RO, RW 세 줄로 나뉘어 있습니다.
- `offset` 값은 각 세그먼트가 **파일의 어느 위치**에서 왔는지를 알려줍니다. 예를 들어 systemd의 RO는 파일의 `0x1c000` 위치부터, RW는 `0x20000` 위치부터 매핑되었습니다.

##### ② 프로세스는 프로세스 주소 공간(전체 가상 주소 공간)을 혼자서 다 사용한다고 생각한다

- 두 프로세스 모두 같은 구조의 주소 공간을 갖고, 각자 그 공간 전체를 독점한다고 여깁니다.
- 실제로는 **프로세스마다 존재하는 페이지 테이블**을 MMU가 참조해 가상 주소를 서로 다른 물리 주소로 변환하기 때문에 가능합니다.
- 따라서 한 프로세스가 다른 프로세스의 메모리를 건드릴 수 없어 **메모리 보호**가 이루어집니다.

##### ③ 다만, 커널 공간은 모든 프로세스가 공통으로 사용하는 공간이다

- 유저 공간은 프로세스마다 다르게 매핑되지만, 커널 공간은 **모든 프로세스에서 같은 커널**로 매핑됩니다.
- 그래서 어떤 프로세스가 시스템 콜을 호출하든 같은 커널 코드와 자료구조를 사용합니다.
- `maps`는 유저 공간만 보여주므로 96쪽 출력에는 커널 공간이 나타나지 않습니다. 커널 공간은 유저 프로그램이 직접 접근할 수 없습니다.

---

#### 6. 추가 내용

##### 공유 라이브러리는 물리 메모리에서 하나만 사용된다

| 비교 | 1번 프로세스 | 2539번 프로세스 |
|---|---|---|
| libc CODE 가상 주소 | `0x7ffec6f10000` | `0x7fff25ef0000` |
| inode | `6048` | `6048` |
| 파일 내 offset | `00000000` | `00000000` |

- 가상 주소는 다르지만 **같은 파일의 같은 위치**입니다.
- 읽기 전용인 CODE와 RO는 두 프로세스의 페이지 테이블이 **같은 물리 메모리**를 가리키므로, libc 코드는 물리 메모리에 한 번만 올라갑니다. 프로세스가 수백 개여도 libc 코드는 하나만 있으면 됩니다.
- RW는 `p`(private)이므로 처음에는 공유하다가 **값을 수정하는 순간 프로세스별로 복사**됩니다(Copy-on-Write). 그래서 전역 변수는 프로세스마다 독립적입니다.


##### 주소가 프로세스마다 다른 이유: ASLR

- 메인 프로그램은 `0x5555...` 근처, 라이브러리와 스택은 `0x7fff...` 근처라는 큰 틀은 같지만 세부 주소는 프로세스마다 다릅니다.
- 이는 **ASLR**(Address Space Layout Randomization) 때문으로, 공격자가 메모리 위치를 예측하지 못하도록 실행할 때마다 주소를 무작위로 배치하는 보안 기법입니다.
- 같은 프로그램을 다시 실행해도 주소가 달라집니다.

---

### 종료 상태

> **종료 상태는 프로세스가 종료된 원인을 반영하는 데이터이다**

- 프로세스의 종료를 기다리거나 확인하는 함수들은 대부분 **종료 상태를 리턴**합니다.
- 종료 상태는 16비트(2바이트)로, 다음과 같이 구성됩니다.

| exit code (상위 8비트) | 시그널 번호 (하위 8비트) |
|:-:|:-:|

| 구분 | 유효한 경우 | 들어가는 값 | 추출 매크로 |
|---|---|---|---|
| **exit code** | 프로세스가 **스스로 종료**한 경우 | `main()`의 리턴 값 또는 `exit()`의 인자 | `WEXITSTATUS` |
| **시그널 번호** | 프로세스가 시그널에 의해 **강제 종료**된 경우 | 종료시킨 시그널 번호 | `WTERMSIG` |

> ☑ **exit code와 시그널 번호 중 하나만 유효하다**
> 시그널 번호가 0이면 exit code가 유효하고, 0이 아니면 시그널 번호가 유효합니다.

| 종료 상태 | 해석 |
|:-:|---|
| `0x0000` | exit code가 `0x00` → 정상 종료 |
| `0x0200` | exit code가 `0x02` |
| `0x0001` | 시그널 번호가 `0x01` → 시그널 1번에 의한 종료 |

---

### system()

#### 1. 함수 원형

```c
int system(const char *command);
```

| 항목 | 설명 |
|---|---|
| 기능 | `/bin/sh -c command`를 실행하는 것과 동일 → 명령이 종료될 때까지 sleep 하면서 기다림 |
| 리턴 | ① 자식 생성 실패 시 `-1`<br>② `command`가 `NULL`이면 `/bin/sh` 존재 시 `0`, 존재하지 않으면 0 이외의 값<br>③ 그 외의 경우 **`/bin/sh`의 종료 상태**(exit code + 시그널 번호) |
| command | 실행할 명령 → 쉘에서 실행하는 것처럼 기입 |
| 사용 예 | `ret = system("ls -l");` |

- 주로 다루는 것은 ③번 경우입니다.
  - `/bin/sh`가 없거나 command를 실행할 수 없으면 exit code는 `0x7f`(127)
  - `/bin/sh`가 command를 정상적으로 실행하면 **command의 exit code**가 그대로 적용됨

#### 2. 동작 원리

`system()`은 쉘을 거쳐 명령을 실행하므로, 내부적으로 **프로세스가 두 단계로 생성**됩니다.

| 단계 | 동작 |
|:-:|---|
| ① | app(PID 1000)이 `system("ls")` 호출 → `/bin/sh`(PID 1001)를 자식으로 생성 |
| ② | `/bin/sh`가 `ls`(PID 1002)를 실행 |
| ③ | `ls` 종료 → `/bin/sh`가 종료 상태를 받음 |
| ④ | `/bin/sh` 종료 → 그 종료 상태가 app의 `system()` 리턴 값이 됨 |

#### 3. [EX05-01] 실행 결과 분석

```c
ret = system("ls -l");
printf("-> ret = %x (%#x)\n", ret, WEXITSTATUS(ret));

ret = system("wrong command");
printf("-> ret = %x (%#x)\n", ret, WEXITSTATUS(ret));

ret = system("sleep 3");
printf("-> ret = %x (%#x)\n", ret, WEXITSTATUS(ret));

ret = system("ls /etc | grep init > init.txt");
printf("-> ret = %x (%#x)\n", ret, WEXITSTATUS(ret));
```

```bash
$ ./system
```

| 명령 | ret (종료 상태) | WEXITSTATUS(ret) | 설명 |
|---|:-:|:-:|---|
| `ls -l` | `0x0000` | `0x00` | 정상 종료 |
| `wrong command` | `0x7f00` | `0x7f` | 실행할 수 없는 명령 → exit code 127 |
| `sleep 3` | `0x0000` | `0x00` | 3초 대기 후 정상 종료 |
| `ls /etc \| grep init > init.txt` | `0x0000` | `0x00` | 파이프·리다이렉션은 쉘이 처리, 마지막 명령(`grep`)의 exit code가 적용됨 (일치하는 줄이 있으면 0) |

> 💡 `system()`은 쉘을 통해 실행하므로 `|`, `>` 같은 쉘 문법을 그대로 사용할 수 있습니다.

---

### exec()

#### 1. 함수 원형

```c
int execl(const char *path, const char *arg, ...);
int execlp(const char *file, const char *arg, ...);
```

| 항목 | 설명 |
|---|---|
| 기능 | **현재 프로세스를 새로운 프로세스로 교체** |
| 리턴 | 에러 발생 시 errno 설정 후 `-1` → **성공 시 리턴하지 않음** |
| path | 교체되어 실행될 프로그램의 경로 → 절대 경로, 상대 경로 모두 가능 |
| file | 교체되어 실행될 프로그램의 이름 → 환경 변수 `PATH`에 포함된 경로에서 검색 |
| arg | 실행될 프로그램에 전달할 인자 → `argv[0]`, `argv[1]`, ...로 전달 → **반드시 `NULL`로 끝나야 함** |
| 사용 예 | `ret = execl("/bin/ls", "ls", "-l", NULL);` |

> ☑ 용법에 따라 다음과 같은 유사 함수들이 존재한다 → 자세한 용법은 `man` 참조
> ```c
> int execle(const char *path, const char *arg, ..., char * const envp[]);
> int execv(const char *path, char *const argv[]);
> int execvp(const char *file, char *const argv[]);
> int execve(const char *file, char *const argv[], char *const envp[]);
> int execvpe(const char *file, char *const argv[], char *const envp[]);
> ```

> 💡 이름 규칙: `l` = 인자를 목록(list)으로 나열, `v` = 배열(vector)로 전달, `p` = `PATH`에서 검색, `e` = 환경 변수(envp) 직접 지정

#### 2. [EX05-02] 실행 결과 분석 (`exec.c`)

```c
pid_t pid;
int main(int argc, char **argv)
{
    int i, ret;
    printf("[%d] running %s\n", pid = getpid(), argv[0]);

    ret = execl("/bin/ls", "ls", "-l", NULL);   // (A)

    printf("[%d] ret = %d\n", pid, ret);
    printf("[%d] terminted\n", pid);

    return EXIT_FAILURE;
}
```

```bash
$ ./exec
```

- `"/bin/ls"`는 실행할 프로그램의 경로이고, 그 뒤의 인자들이 `/bin/ls`의 `main(int argc, char **argv)`로 전달됩니다.
  - `argv[0]` → `"ls"`, `argv[1]` → `"-l"` → 결과적으로 `ls -l`이 실행됨
- `execl()`이 성공하면 프로세스 자체가 `ls`로 교체되므로, **아래의 `printf()`와 `return`은 실행되지 않습니다.**

#### 3. A를 변경한 경우

| | 코드 | 결과 |
|:-:|---|---|
| B | `execl("/bin/ls", "xxx", "-l", NULL);` | 정상 실행. 경로는 그대로이고 `argv[0]`만 `"xxx"`로 바뀜 (프로그램 이름일 뿐이라 동작에는 영향 없음) |
| C | `execl("ls", "ls", "-l", NULL);` | **실패**. `execl()`은 `PATH`를 검색하지 않으므로 현재 디렉터리의 `ls`를 찾음 → 없으므로 `-1` 리턴 후 `ret = -1`, `terminted` 출력 |
| D | `execlp("ls", "ls", "-l", NULL);` | 정상 실행. `execlp()`는 `PATH`에서 `ls`를 검색해 `/bin/ls`를 찾음 → A와 동일 |

---

### fork()

#### 1. 함수 원형

```c
pid_t fork(void);
```

| 항목 | 설명 |
|---|---|
| 기능 | **자신을 복제하여 자식 프로세스를 생성** |
| 리턴 | 성공 시 **부모는 자식의 PID**, **자식은 `0`**을 리턴<br>실패 시 부모는 errno 설정 후 `-1` 리턴 (자식은 생성되지 않음) |

> **자식 프로세스는 부모 프로세스와 거의 동일하다**

- 자식 프로세스는 고유의 **PID**를 갖습니다.
- 자식 프로세스의 **PPID**는 부모 프로세스의 PID와 일치합니다.

#### 2. [EX05-03] 프로세스 복제 프로그램 분석 (`fork.c`)

```c
pid_t pid;                       // 전역 변수

/* main() 내부 */
pid_t pid_temp;                  // 로컬 변수
char *msg = "none";

printf("[%d] running %s\n", pid = getpid(), argv[0]);
pid_temp = fork();               // 프로세스 복제 → 부모와 자식의 리턴 값이 다름
if (pid_temp == -1) {
    return EXIT_FAILURE;
}
else if (pid_temp == 0) {        // (A) 자식만 수행 → 자식은 fork()의 리턴이 0
    pid = getpid();
    msg = "this is child";
    sleep(3);
}
else {                           // (B) 부모만 수행 → 부모는 fork()의 리턴이 자식의 PID
    msg = "this is parent";
    sleep(5);
}
printf("[%d] pid_temp = %d, msg = %s, ppid = %d\n",
       pid, pid_temp, msg, getppid());
return EXIT_SUCCESS;
```

```bash
$ ./fork
```

#### 3. 변수 변화 추적

> ☑ **`fork()` 호출 후 부모와 자식은 개별적인 실행 단위이다 → 변수를 공유하지 않는다**
> 변수 공유의 경우 파이프, 메세지 큐, 공유 메모리 같은 방법 존재 : 프로세스간 통신 방법

| 변수 | 부모 프로세스 (PID=1000) | 자식 프로세스 (PID=1001) |
|---|---|---|
| `pid` | `0` → `1000` | `1000` → `1001` |
| `pid_temp` | `???` → `1001` | `???` → `0` |
| `msg` | `"none"` → `"this is parent"` | `"none"` → `"this is child"` |

| 순서 | 동작 |
|:-:|---|
| (1) | 부모가 `fork()` 호출 → **시스템 콜**로 커널 공간 진입 |
| (2) | 커널이 프로세스를 복제하고, 복제된 프로세스를 깨움 → **자식 프로세스 생성** |
| (3) | 부모에게는 자식의 PID(`1001`)를, 자식에게는 `0`을 리턴 |

> 💡 자식은 `fork()` 시점의 부모 메모리를 그대로 복사받기 때문에 `pid`가 `1000`인 상태에서 시작합니다. 이후 각자 값을 바꿔도 서로에게 영향을 주지 않으며, 이는 앞에서 본 **Copy-on-Write** 덕분에 효율적으로 처리됩니다.

---

### 자식 프로세스 종료 대기

#### 1. wait()

```c
pid_t wait(int *status);
```

| 항목 | 설명 |
|---|---|
| 기능 | 자식 프로세스 중 **아무나** 종료되기를 기다림 |
| 리턴 | 성공 시 종료된 자식의 PID, 실패 시 errno 설정 후 `-1` |
| status | `NULL`이 아니면 status가 가리키는 곳에 **종료 상태**가 저장됨 |

#### 2. waitpid()

```c
pid_t waitpid(pid_t pid, int *status, int options);
```

| 항목 | 설명 |
|---|---|
| 기능 | **특정 PID**를 가진 자식 프로세스의 종료를 기다림 |
| 리턴 | 성공 시 종료된 자식의 PID<br>`WNOHANG` 사용 시 자식이 아직 종료되지 않았으면 `0`<br>실패 시 errno 설정 후 `-1` |

| 인자 | 값 | 의미 |
|---|:-:|---|
| pid | 0 이상 | PID가 `pid`인 자식의 종료를 기다림 |
| | `-1` | 자식 중 아무나 종료되기를 기다림 → `wait(&status)`는 `waitpid(-1, &status, 0)`과 동일 |
| | -1 미만 | 절대값을 PGID(프로세스 그룹 ID)로 해석 → `-1234`이면 PGID가 1234인 자식을 기다림 |
| options | `0` | 자식의 종료를 기다림 (블로킹) |
| | `WNOHANG` | 기다리지 않고 즉시 리턴 (논블로킹) |

#### 3. [EX05-04] wait() 구현 분석 (`wait.c`)

```c
pid_temp = fork();
if (pid_temp == -1) {
    return EXIT_FAILURE;
}
else if (pid_temp == 0) {
    pid = getpid();
    msg = "this is child";
    sleep(3);
}
else {
    pid_t pid_wait;
    int status;
    msg = "this is parent";
    printf("[%d] waiting child's termination\n", pid);
    pid_wait = wait(&status);                         // (A)
    printf("[%d] pid %d has been terminated with status %#x\n",
           pid, pid_wait, status);
}
return EXIT_SUCCESS;
```

```bash
$ ./wait
```

| 부모 | 자식 |
|---|---|
| `fork()` 후 `wait()`에서 대기 | `sleep(3)`으로 3초 대기 |
| ⋮ | sleep에서 깨어나 `return EXIT_SUCCESS`로 종료 |
| 자식 종료 시 `wait()`에서 깨어남 → `pid_wait`에 자식 PID(`1001`) 저장 → 종료 | |

| 자식의 종료 방식 | exit code | 시그널 번호 | status |
|---|:-:|:-:|:-:|
| `return EXIT_SUCCESS;` (0) | `0x00` | `0x00` | `0x0000` |
| `return 8;`로 변경 | `0x08` | `0x00` | `0x0800` |

> 💡 exit code는 종료 상태의 **상위 바이트**에 들어가므로, `return 8`의 결과는 `0x0008`이 아니라 `0x0800`입니다. 값을 꺼낼 때는 직접 시프트하지 말고 `WEXITSTATUS(status)`를 사용합니다.

#### 4. A를 waitpid()로 변경하기

**options = 0** (블로킹, `wait()`와 동일하게 동작)

```c
pid_wait = waitpid(pid_temp, &status, 0);
```

**options = WNOHANG** (논블로킹 → 종료될 때까지 직접 반복 확인)

```c
while ((pid_wait = waitpid(pid_temp, &status, WNOHANG)) == 0) {
    printf("[%d] child is still running...\n", pid);
    sleep(1);
}
```

> 💡 `WNOHANG`은 자식이 끝나지 않았으면 바로 `0`을 리턴하므로, 부모는 기다리는 동안 다른 일을 할 수 있습니다.

---

### fork()와 exec() 함께 사용하기

> **`fork()`로 자식을 만들고, 자식에서 `exec()`로 다른 프로그램을 실행한다**

새 프로그램을 실행하면서도 원래 프로세스를 유지하고 싶을 때 쓰는 리눅스의 기본 패턴입니다. 앞에서 본 `system()`도 내부적으로 이 방식으로 동작합니다.

#### [EX05-05] fork()와 exec() 구현 분석 (`fork_exec.c`)

```c
pid_temp = fork();
if (pid_temp == -1) {
    return EXIT_FAILURE;
}
else if (pid_temp == 0) {                 // 자식
    int ret;
    pid = getpid();
    msg = "this is child";
    printf("[%d] changing process to 'ls -l'\n", pid);
    ret = execlp("ls", "ls", "-l", NULL);
    printf("[%d] ret = %d\n", pid, ret);  // exec 실패 시에만 실행됨
    return EXIT_FAILURE;
}
else {                                    // 부모
    pid_t pid_wait;
    int status;
    msg = "this is parent";
    printf("[%d] waiting child's termination\n", pid);
    pid_wait = wait(&status);
    printf("[%d] pid %d has been terminated with status %#x\n",
           pid, pid_wait, status);
}
return EXIT_SUCCESS;
```

```bash
$ ./fork_exec
```

| 부모 | 자식 |
|---|---|
| `fork()` 후 `wait()`에서 대기 | `execlp()` 호출 → 자식이 `ls -l`로 **교체**됨 |
| ⋮ | `ls -l` 실행 |
| ⋮ | `ls -l` 종료 = 자식 종료 |
| `wait()`에서 깨어나 종료 상태 출력 후 종료 | |

> 💡 `execlp()`가 성공하면 리턴하지 않으므로, 그 아래의 `printf()`와 `return EXIT_FAILURE`는 **exec가 실패했을 때만** 실행됩니다.
