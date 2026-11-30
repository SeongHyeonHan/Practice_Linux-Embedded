 # Embedded Linux

## 1과. Linux Command

* `terminal` : `shell`의 입출력을 담당한다.
* `shell` : `Linux OS`에 명령을 전달하기 위한 명령어 해석기
  * `shell` 하나 당 `terminal` 하나를 사용한다.

#### 명령어 사용

* 명령 프롬프트 구조
  * 예시: `willtek@raspberrypi:~/work $ ls -l`
  * 계정 이름 : `willtek`
  * 시스템 이름 : `raspberrypi`
  * 작업 위치 : `~/work`
  * 프롬프트 기호 : `$` (일반 사용자) | `#` (관리자)
  * 명령어 : `ls -l`

#### 명령어 사용 매뉴얼

* `man` : 명령어나 함수 등 명령의 매뉴얼을 출력한다.
  * `-k` : 명령어가 포함된 페이지의 리스트를 출력
  * `-N` : `N`번 섹션에 있는 명령의 매뉴얼 페이지 출력

#### 매뉴얼 페이지 구성

* `Name` : 명령에 대한 간략한 설명
  * 예시: `ls - list directory contents`
* `Synopsis` : 명령어 사용 형식
  * 예시: `ls [OPTION]... [FILE]...`
* `Description` : 명령어 세부 내역 기술
  * 예시: `List information about the FILEs (the curren... -a, --all do not ignore entries starting with.`

---

## 1. Linux 기본 명령

#### 외부 명령 vs 쉘 내장 명령

* `which` : 명령어가 저장된 위치를 출력 (외부 명령일 경우 사용)
* `help` : `which`로 명령어의 위치를 확인할 수 없을 때 사용 / 명령어의 사용법을 출력
* `type` : `shell` 내장 함수일 경우 `<> is a shell builtin` 출력 | 아닐 경우 명령의 주소 출력

#### Directory 관리 명령

* `pwd` : 현재 `Directory`를 출력
* `cd` : `Directory`를 이동
  * 예시: `cd ~ ./ .. /usr -`
  * `~` : `Home` `Directory`
  * `.` : 현재 `Directory`
  * `..` : 상위 `Directory`
  * `/` : 최상위 `Directory`
  * `-` : 직전 `Directory`
* **절대 경로** : `/`, `~`로 시작하는 경로 (절대 경로가 아니면 모두 상대 경로)
* `ls` : 현재 `Directory`의 파일 정보 출력
  * `-a` : 모든 파일 출력 (`.`으로 시작하는 숨김 파일 포함)
  * `-l` : 파일 정보를 자세히 출력
  * `-al` : `-a`와 `-l` 옵션을 함께 적용하여 출력
* `mkdir` : `Directory` 생성
  * 예시: `mkdir my_dir`
  * `-p` : 중간에 없는 `Directory`를 자동으로 생성
* `rmdir` : `Directory` 삭제

---

#### 예제 : Directory 관리

1. 자신의 홈 디렉터리로 이동 후 `tdir1`을 생성한다.
   * `cd ~`
   * `mkdir tdir1`
2. `/etc`로 이동 후 `~/tdir1` 아래에 `tdir2`를 생성한다.
   * `cd /etc`
   * `mkdir ~/tdir1/tdir2`
3. 한 번에 위에서 생성한 `tdir2`로 이동한다.
   * `cd ~/tdir1/tdir2`
4. 홈 디렉터리로 이동 후 `tdir1`을 삭제한다.
   * `cd ~`
   * `rmdir ~/tdir1/tdir2`
   * `rmdir ~/tdir1`

---

#### 파일 관리 명령

* `file` : 파일 정보 출력 (Text file, ELF format 등)
* `stat` : 타임스탬프를 포함하는 파일 정보 출력
  * `Access` : 파일 내용을 읽을 때 갱신
  * `Modify` : 파일 내용을 수정할 때 갱신
  * `Change` : 파일 속성 또는 내용을 변경할 때 갱신
* `touch` : 빈 파일 생성 또는 기존 파일의 타임스탬프 갱신
* `cp` : `File`이나 `Directory` 복사
  * 예시: `cp hello.c hello_1.c`
  * `-i` : 덮어쓸지 여부 확인
  * `-f` : 파일이 열리지 않으면 강제로 지우고 재시도
  * `-f Templates` : 복수의 소스 파일 복사
  * `-r` : `Directory` 전체 복사 (이미 존재할 경우 하위 디렉터리로 복사)
* `mv` : `File`이나 `Directory` 이동 또는 이름 변경
  * 예시: `mv hello_1.c hello_2.c`
  * `-f` : 무조건 덮어씀
  * **주의 사항** : 원치 않게 `File`이나 `Dir` 이름이 변경될 수 있음
* `rm` : `File`이나 `Directory` 삭제
  * 예시: `rm MyDir/hello_1.c` *(원문 표기 유지)*
  * `-r` : `Directory` 삭제
  * `-f` / `-rf` : 대상이 없거나 실패해도 에러 메시지 미출력
* `ln` : `File` 링크 생성
  * 예시: `ln -s /etc/issue myissue`
  * `-s` : `Symbolic Link File` 생성
  * 가리키는 주소의 `.exe`, `Dir`과 이어져 간편한 접근 가능

---

#### 예제 : File 관리

1. `/etc` 디렉터리를 통째로 홈 디렉터리에 복사한다.
   * `cp -r /etc ~`
2. 홈 디렉터리에 복사한 `etc` 디렉터리의 이름을 `my_etc`로 변경한다.
   * `mv etc my_etc`
3. 홈 디렉터리에 `my_backup` 디렉터리를 생성한다.
   * `mkdir my_backup`
4. `my_etc`를 `my_backup`으로 이동한다.
   * `mv my_etc my_backup`
5. `my_backup` 디렉터리를 삭제한다.
   * `rm -rf my_backup`

---

#### 텍스트 파일 보기 명령

* `cat` : 텍스트 파일 내용을 화면에 출력 / 서로 다른 파일을 연결할 때 사용 (Redirection [`>`])
  * 예시: `cat /etc/services`
* `more` / `less` : 텍스트 파일 내용을 화면에 한 페이지씩 출력
  * `more` : 한 페이지씩 출력
  * `less` : `more` 기능에 상·하 이동 등 탐색 기능 추가
* `head` / `tail` : 텍스트 파일의 시작 / 끝 부분 출력
  * 예시: `head -5 /etc/profile` / `tail -20 /etc/profile`
  * `-[N]` : `head`는 첫 `N`줄, `tail`은 끝 `N`줄 출력 (`N` 생략 시 기본 10줄)

---

## 2. 사용자와 그룹

### 사용자와 그룹 개요

1. `Linux`는 여러 사람이 동시에 시스템에 접근 가능한 `multi user OS`
   * **관리자** : 모든 기능을 사용할 수 있는 사용자
   * **시스템 사용자** : 특정 기능만 접근하는 사용자
   * **일반 사용자** : 로그인 등을 통해 시스템에 접근하여 사용하는 사용자

---

#### Group

* 여러 사용자를 묶어서 관리할 목적으로 생성
  * 계정 필드 구성 : `사용자 이름` : `사용자 암호` : `UID` : `GID` : `설명` : `사용자 홈 디렉터리` : `사용자 로그인 쉘`
  * **사용자 암호** : 암호화된 암호 (`x`일 경우 `/etc/shadow`에 저장, `sudo` 권한 필요)
  * `UID` : 사용자 고유 번호 (`0` : 관리자 | `1 ~ 999` : 시스템 사용자 | `1000 이상` : 일반 사용자 — 시스템에 따라 번호 수가 변화할 수 있음)
  * `GID` : 사용자가 속한 `주 그룹` 고유 번호
    * 모든 사용자는 하나의 `주 그룹`과 복수의 `보조 그룹`에 포함됨
    * 사용자가 생성한 모든 파일은 `주 그룹`이 소유함
    * `보조 그룹`은 특정 리소스에 대한 접근 권한 공유에 사용
  * 그룹 관리는 관리자 권한으로 처리
  * **그룹에 속한 사용자들** : 해당 그룹을 보조 그룹으로 가지는 사용자들을 `,`로 구분

---

#### 과제 1. `willtek`이 속한 보조 그룹 찾기

* **`id` 명령으로 찾기**
  * `id <User>` / `groups <User>` : `<User>`가 속한 모든 그룹 목록 출력
    * `-g` : 사용자가 속한 주 그룹만 출력
    * `id -Gn willtek | sed "s/\b$(id -gn <User>)\b//g" | xargs` : 사용자가 속한 보조 그룹만 출력
    * `id` 출력 값 :
      `uid=1000(willtek)gid=1000(willtek)groups=1000(willtek),4(adm),20(dialout),24(cdrom),27(sudo),29(audio),44(video),46(plugdev),60(games),100(users),102(input),105(render),110(netdev),115(lpadmin),993(gpio),994(i2c),995(spi)`

* **`grep` 명령으로 찾기**
  * `grep "<User>:" /etc/group` : 주 그룹 관련 항목 출력
    * 출력 값 : `willtek:x:1000:`
  * `grep "<User>" /etc/group` : 보조 그룹 관련 항목 출력
    * 출력 값 :
      * `adm:x:4:willtek`
      * `dialout:x:20:willtek`
      * `cdrom:x:24:willtek`
      * `sudo:x:27:willtek`
      * `audio:x:29:pulse,willtek`
      * `video:x:44:vnc,willtek`
      * `plugdev:x:46:willtek`
      * `games:x:60:willtek`
      * `users:x:100:willtek`
      * `input:x:102:lightdm,willtek`
      * `render:x:105:vnc,willtek`
      * `netdev:x:110:willtek`
      * `spi:x:995:willtek`
      * `i2c:x:994:willtek`
      * `gpio:x:993:willtek`
      * `lpadmin:x:115:willtek`

---

## 3. 파일 접근 권한

#### 파일 종류

* `-` : 정규 파일 (실제 존재하는 파일)
* `d` : `Directory` 파일
* `l` : `Symbolic Link` 파일
* `c` : 문자 디바이스 파일
* `b` : 블록 디바이스 파일
* `p` : 파이프
* `s` : 소켓

* `ls -l /var/log/wtmp`
  -> `-` (파일 종류) `rw-rw-r--` (접근 권한) `1` `root` (소유자) `utmp` (소유 그룹)

---

#### 접근 권한

* `r` : (non dir) 읽기 가능 | (dir) 파일 목록 보기 가능
* `w` : (non dir) 쓰기 가능 | (dir) 파일 생성 및 삭제 가능
* `x` : (non dir) 실행 가능 | (dir) 진입 가능
* `-` : 해당 기능 불가능
  * `rwx|rwx|rwx`와 같이 표시 : `1. user` `2. group` `3. other`

---

#### 파일 보안 명령

* `chmod` : 파일의 접근 권한을 변경
  * `8진 모드` : 접근 권한 전체를 한 번에 변경
    * 8진 -> 2진 (`111` : `rwx`) : (`110` : `rw-`) : (`100` : `r--`)
  * `기호 모드` : 접근 권한 일부를 선택적으로 변경
    * `(a : 모든 사용자)` : `(u : 소유자)` : `(g : 소유 그룹)` : `(o : 나머지 사용자)` || `(+ : 추가)` : `(- : 제거)`
    * `a-x` : `(a, u, g, o)(+, -)(r, w, x)`
* `chown` : 소유자 및 소유 그룹 변경
* `chgrp` : 소유 그룹을 변경
* `umask` : 파일 생성 시 특정 접근 권한을 비활성화 (`process` 의존적)
  * **실수로 불필요하거나 위험한 권한의 활성화를 방지**
  * `umask` 값을 출력하거나 수정할 수 있는 명령
  * 모든 `process`는 `umask` 값을 가지고 있음
    * `umask` : `0022` (`shell`이 가지고 있는 `umask` 값)
  * `umask` : `8진수` | `0022` -> `0` (특별 권한) `022` (접근 권한 : `user` `group` `other`) -> 여기선 `group`과 `other`의 `w` 접근 권한 비활성화
  * **예제 실행 결과**
    * `willtek@raspberrypi:~ $ ls -l aaa`
    * `-rw-r--r-- 1 willtek willtek 0 Nov 23 23:20 aaa`
    * `willtek@raspberrypi:~ $ umask 0002`
    * `willtek@raspberrypi:~ $ umask`
    * `0002`
    * `willtek@raspberrypi:~ $ touch bbb`
    * `willtek@raspberrypi:~ $ ls -l bbb`
    * `-rw-rw-r-- 1 willtek willtek 0 Nov 23 23:20 bbb`
      * `bbb`에선 `umask` 값이 `0002` (기존의 `0022`와 비교해서 `group` 접근 권한 중 `w`를 비활성화시키지 않음)이므로 접근 권한은 `-` (파일의 종류) | `rw-rw-r--` (파일 접근 권한)으로 출력
* `grep` : 파일 검색 명령
  * 예시: `grep root /etc/passwd` : `/etc/passwd`에서 `root`를 포함한 행 출력
  * `-v` : 기존 명령과 반대로 포함하지 않는 행을 출력
  * 예시: `grep root /etc/*` : `/etc` 밑에 있는 모든 파일 검색 (`*` : 현재 `Directory`의 모든 파일을 의미)
  * `-i` : 대소문자를 구분하지 않음
  * `-w` : 정확히 일치하는 단어 검색
  * `-c` : 파일 별 패턴을 포함한 행의 수를 출력
  * `-r` : 하위 `Directory`도 모두 검색
  * `-rn` : 행 번호도 출력

---

#### Standard I/O와 Redirection

**표준 입출력 : `process`가 외부와 데이터를 교환하기 위한 통로**
* `표준 입력 | 표준 출력 | 표준 에러` (실제 장치는 상황에 따라 다름)
* `표준 입출력`은 `부모`에게 상속 받음
* `ls` -> `ls` 명령을 `표준 입력`으로 입력
* `desktop Documents...` : 명령의 결과를 `표준 출력`으로 출력
* `ls xxx` : `ls xxx` 명령을 `표준 입력`으로 입력
* `ls: cannot access 'xxx': ...` : 명령의 결과를 `표준 에러`로 출력

**Redirection : `표준 입출력`을 특정 파일로 재지정함**
* `ls -l > ls.txt` : 명령의 결과를 표준 출력 대신 `ls.txt`로 출력 (기존 내용에 덮어씀)
* `echo "test failed" >> log.txt` : `log.txt`에 추가됨 (기존 내용에 이어서 작성)
* `cat` : 표준 입력으로 받은 내용을 출력
  * `cat < ls.txt` : `표준 입력`으로 `ls.txt`를 사용
* `cat < log.txt` : 부모 `shell` 파일을 읽음
* `cat log.txt` : `shell`이 파일을 읽음
* `0 : 표준 입력` `1 : 표준 출력` `2 : 표준 에러` `& : 입출력 + 에러`
  * `2>` : 표준 에러를 특정 파일로 재지정
  * `2>&1` : 에러를 정상 출력과 같은 파일에 출력

**Pipe : 앞 명령의 표준 출력을 뒤 명령의 표준 입력으로 전달**
* `ls -l /etc | grep conf` : `conf`가 있는 파일을 찾음
* `ls -l /etc | grep conf | less` : `conf`가 있는 파일을 `less`로 봄
* `cat /etc/passwd | grep sys` : `passwd`에서 `sys`가 포함된 행 출력
* `cat /etc/passwd | grep sys | grep -v run` : `passwd`에서 `sys`가 포함되고 `run`이 포함되지 않는 행 출력

---

#### 예제 : 파일 및 텍스트 검색

1. `/etc` 디렉터리에서 (하위 디렉터리 제외) 접근 권한이 `755`인 디렉터리를 모두 출력하라
   * `ls -l /etc | grep ^drwxr-xr-x`
2. `/etc` 디렉터리에서 (하위 디렉터리 제외) 파일명에 `bash`와 `comp`를 동시에 포함한 파일 (디렉터리도 포함)을 모두 출력하라
   * `ls /etc | grep bash | grep comp` (`-R`을 포함하면 하위 디렉터리를 포함함)
3. `/etc/services` 파일에서 `tcp`와 `daemon`은 포함하지만 `service`는 포함하지 않는 행을 모두 출력하라
   * `cat /etc/services | grep tcp | grep daemon | grep -v service`
4. 저장된 커널 메시지를 출력하는 `dmesg` 명령의 결과 중 `enabled`를 포함한 행을 모두 출력하라
   * `dmesg | grep enabled`

---

#### 과제 2. `glob` 문자에 대해 조사하기 [`*`, `?`, `[]`]

* 의미 : 리눅스 운영체제에서 한 번에 여러 개의 파일을 찾을 때 사용해온 패턴 매칭 기법
* 쓰임새 :
  * `*` : 길이와 상관없이 모든 문자열과 부합한다.
    * `a*` : `a`로 시작하는 모든 파일
  * `?` : `?` 위치의 글자와 1:1로 매칭된다.
    * `a?` : `ab`, `ac`, `a0` 등 (단, `acv`와 같은 문자열은 매칭되지 않는다.)
    * `a??` : `avx`, `axc`, `a01` 등
    * `?` 패턴은 여러 개 사용할 수 있다.
  * `**` : `Dir` 사이에 사용되면 해당 위치에 있는 모든 `Dir`과 매칭된다.
    * `logs/**/X.log` : `logs/.../X.log`가 있다면 중간 `Dir`의 이름과 개수는 무시할 수 있다.
    * `logs/**/X.log` -> `logs/bin/X.log`, `logs/a/b/X.log` 등
  * `{}` : 여러 문자 패턴을 하나로 통합할 수 있다.
    * `.{jpg,JPG}` -> 확장자가 `jpg`인 파일과 `JPG`인 파일을 동시에 찾을 수 있음
  * `[]` : 문자의 범위를 기준으로 파일을 찾을 때 사용
    * `*[aeiou]*` -> `a`, `e`, `i`, `o`, `u`가 들어간 파일 찾기
    * `[A-Z]*` -> 대문자 이름으로 시작하는 파일 찾기
  * `()` : `?`, `*` 바로 뒤에 `()`를 사용하면 선택지를 제한한다.
    * `?(ab|cd)` -> `ab` 또는 `cd` 문자열, `null` 문자열과 매칭된다.
    * `*(ab|cd)` -> `ab`, `abab`, `cdaf`와 같이 포함된 문자열이 시작하는 파일과 매칭된다.

---

## 2과. Shell Script

* `shell` : `User`와 `Linux OS` 사이의 인터페이스 역할을 하는 프로그램
  * 윈도우의 CMD와 비슷하지만 더 강력한 기능을 제공함
  * `shell`에는 `sh`, `dash`, `bash`, `ksh`, `csh` 등 다양한 쉘이 있다.
  * `sh` : `system`용 `shell`로 다른 `shell`을 `Symbolic Link`하고 있음
  * `dash` : `bash`보다 기능은 적지만 실행 속도가 빠르고 메모리 사용량이 적음 -> `User`보다는 `System`용에 적합
  * `bash` : `User`가 사용하기 적합한 `shell`
  * `shell`은 스크립트 언어로 작성된 프로그램을 실행시킬 수 있다.
    * 컴파일 언어 : `C`, `C++` 등 `source`를 `compile`해서 기계어로 변환 후 실행 => `system`에 종속적
    * 스크립트 언어 : `shell script`, `python` 등 `source`를 `인터프리터`가 실행 => `system`에 비종속적

---

#### 실습 : Shell script 작성 및 실행

**`hello.sh` 파일을 생성**

* `#!/bin/bash` : `#!`은 스크립트를 실행할 프로그램 `Shell`의 절대 경로를 지정 (없을 경우 지정된 `shell`로 자동 지정)
* `#print messages` : 주석 처리
* `echo "Hello! Shell script"` : `echo`(명령어) `"Hello! Shell script"` (출력 내용)
* `exit 0` : 값을 반환하고 `shell` 종료
  * `exit`가 없다면 마지막에 실행된 명령의 값을 반환하고 종료

**실행 권한 부여 후 실행**

* `chmod a+x hello.sh`
* `./hello.sh`
* `Hello! Shell script`

**실행 결과**

* `Hello! Shell script`

---

#### 예제 : 변수

**변수는 기본적으로 문자열로 저장 / 선언이 없어도 사용 가능**

* `name=linux` : `name`에 `"linux"` 대입
  * 대입 연산과 변수 사이에 공백이 있으면 안 됨
* `echo name: $name`
  * `name` : `name` 출력, `$name` : `name` 변수의 값이 출력
* `echo name: ${name}`
  * `echo name: $name`과 동일
* `name=programming`
  * `name`에 `programming` 대입
* `echo name: $name`
  * `name` 값 `programming` 출력
* `echo course: $course`
  * `course:`만 출력

---

#### 예제 : Quoting

`var=hello`

* `touch aaa bbb` : 파일 `aaa`, `bbb` 생성
* `touch "aaa bbb"` : 파일 `aaa bbb` 생성
* `echo $var` : `hello` 출력
* `echo "$var"` : `hello` 출력 + `$`, `` ` ``, `\`를 특수 용도로 인식
* `ls /etc/issue*` : `issue`로 시작하는 파일 실행
* `ls "/etc/issue*"` : 에러 발생 : `*`이 특수 기호가 아닌 문자로 인식
* `touch 'ccc ddd'` : `ccc ddd` 파일 생성
* `echo '$var'` : `$var` 출력 됨 (`''`는 모든 특수 기호를 문자로 인식함)
* `ls '/etc/issue*'` : 에러

---

#### ESCAPING

1. `\` : 문자의 특수 기능을 제거
2. `\` : 문자에 특수 기능을 부여

**특수 기능 제거 예제**

* `echo \$var` : `$var` 출력 (`$`의 특수 기능이 제거됨)
* `echo \\$var` : `\hello` 출력 (`\`의 특수 기능이 제거됨)
* `echo \"$var\"` : `"hello"` 출력 : `"`의 특수 기능이 제거됨
* `echo \'$var\'` : `'hello'` 출력 : `'`의 특수 기능이 제거됨
* `echo \'pwd\'` : `'pwd'` 출력
* `echo \a\b\c\d` : `abcd` 출력
* `echo "\a\b\c\d"` : `\a\b\c\d` 출력

**특수 기능 부여**

* `echo -e` 같은 특정 명령과 ASCII에서 적용
* `\n` : 줄 바꿈
* `\r` : 리턴
* `\t` : 탭
* `\v` : 버티컬 탭
* `\b` : 백스페이스
* `\a` : 부저
* `\xHH` : 16진수
* `\0nnn`, `\nnn` : 8진수

**특수 기능 부여 예제**

* 문자 처리는 `echo` / ASCII 처리는 `shell`이 담당
* `echo 111\n222\t333` : `\`는 무시되고 출력
* `echo "111\n222\t333"` : `\`가 문자 취급되어 같이 출력
* `echo -e "111\n222\t333"` : `\n`, `\t`에 특수 기능이 부여됨
* `echo -e "\x31\x32\x33"` : `\x`로 16진수 표기
* `echo -e '\x31\x32\x33'` : `\x`로 16진수 표기
* `echo $'\x31\x32\x33'` : `$' '`는 ASCII로 출력해줌

---

#### 실습 : 변수에 문자열 대입

* `name="linux"`
* `course="expert"`

#### linux expert

* `var="$name $course"`
* `echo $var`

#### $linux \expert

* `var="\$$name \\$course"`
  * 특수 문자 `$`의 기능을 제거하고 `$`가 출력되도록 함 -> `\$$name` -> `$linux`
  * 특수 문자 `\`의 기능을 제거하고 `\`가 출력되도록 함 -> `\\$course` -> `\expert`
* `echo $var`

#### $$linux \\expert

* `var="\$\$$name \\\\$course"`
  * 특수 문자 `$`의 기능을 제거하여 출력함 `\$\$$name` -> `$$linux`
  * 특수 문자 `\`의 기능을 제거하여 출력함 `\\\\$course` -> `\\expert`
* `echo $var`

#### experted linux

* `var="${course}ed $name"`
  * 변수 `course`의 값을 꺼냄 -> `expert` -> `${course}` 자리에 대입 -> `experted`
* `echo $var`

#### 실행 결과

* `linux expert`
* `$linux \expert`
* `$$linux \\expert`
* `experted linux`

---

#### 변수 내보내기

* `부모`가 `자식`에게 변수를 전달
* `export` : 내보내기 변수를 설정함
  * `export name=linux` : 설정하면서 변수에 값 대입도 가능
  * 내보내기 변수로 설정되고 `자식`이 실행되면 이후에 `부모`의 변수 값이 변화하더라도 `자식`의 값은 변하지 않는다. (처음 받은 값을 유지)
  * 내보내기 변수로 설정되더라도 `자식`이 가진 변수의 변화는 `부모`가 가진 변수에 영향을 주지 않는다. (다만 `자식`이 또 다른 `자식`을 만들 경우 환경 변수가 그대로 넘어감)
  * 실행되는 시점엔 동일한 변수이지만 실행 중인 시점부터는 변수의 값이 변하더라도 서로 영향을 주지 않는다.

---

#### 지역 변수와 환경 변수

* 현재 `shell`에서 만든 변수는 `지역 변수`, `export`하면 `환경 변수`
* `set` : 모든 변수와 함수를 출력 (`pipe` + `more` 사용하여 확인하면 편리하다.)
* `env` : 환경 변수만 출력
* `unset` : 변수를 제거함 -> `unset PATH`를 실행하면 `PATH`가 사라져 외부 명령을 사용할 수 없게 된다.

**주요 변수**

* **주요 환경 변수**
  * `HOME` : 현재 사용자의 홈 `Directory`
  * `PATH` : 실행할 명령을 찾을 `Directory` 목록
  * `USER` : 사용자의 이름
  * `PWD` : 현재 `Directory`
* **주요 shell 변수**
  * `PS1` : `Shell` 명령 프롬프트 형식
  * `PS2` : 2차 명령 프롬프트 -> 명령을 `\`로 이어서 입력했을 때 표시
  * `RANDOM` : `0 ~ 32767` 사이의 난수
  * `UID` : 현재 사용자의 ID
  * `PPID` : 부모의 프로세스 ID

* `source` : 스크립트가 현재 쉘에서 실행된다.
* **특수 변수**
  * `$#` : 넘어온 옵션과 인자의 개수
  * `$0` : 명령 저장
  * `$1`, `$2` : 넘어온 인자를 순서대로 저장함
  * `$$` : 현재 프로세스의 ID
  * `$?` : 직전 명령의 반환 값을 저장 (명령 수행에 성공하면 `0` 반환 / 실패 시 `1` 이상의 값 반환)

---

#### 과제 1. 명령 치환(command substitution)에 대해 조사 [`` `...` ``, `$(...)`]
* 특정 명령어를 먼저 실행한 후 그 표준 출력 결과를 다른 명령어의 인자나 변수 값으로 끼워 넣는 기능 ( = 명령어 출력 결과를 문자열로 반환한다 )
  * 사용 방법 : `$(명령어)` -> `Today=$(date +%F)` | `ls -la $(pwd)`
  * `"$(...)"` : `줄 바꿈`이나 `공백`이 있더라도 하나의 문자열로 유지
  * `$(...)` (따옴표 미사용 시) : `줄 바꿈`이나 `공백`을 기준으로 나뉘어 여러 인자가 전달될 수 있음 (와일드카드가 확장될 수 있다.)
  * `공백`이나 `줄 바꿈`이 있는 파일 명을 결과로 넘기면 문자열이 쪼개질 수 있으니 주의해야 한다.

#### 과제 2. 받은 인자에서 소문자들만 대문자로 바꾸어 출력하는 스크립트
```bash
#!/bin/bash
echo $1 | tr [:lower:] [:upper:]
exit 0
```

---

## 3과. 응용 프로그램 개발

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

---

**GNU make**
* `make` : 빌드 자동화 유틸리티
  - 프로그램의 기능과 구조가 복잡해 실행파일을 만드는 절차가 복잡할 때 사용
  - 변경된 파일에 대해서만 컴파일이 적용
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
    * `mkdir /home/willtek/work/lib` : `lib` dir을 `work` dir에 생성
    * `cp -a lib/libmycal* /home/willtek/work/lib` : `/home/willtek/work/lib`에 `lib/libmycal*` 복사
    * `LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/home/willtek/work/lib` : 현재 `LD_LIBRARY_PATH`에 `/home/willtek/work/lib` 내용 작성한 후 대입
    * `export LD_LIBRARY_PATH` : `LD_LIBRARY_PATH`를 내보내기 변수로 설정
  * **디폴트 경로(`/lib`, `/usr/lib`)에 공유 라이브러리 복사 및 설정**
    * `sudo cp -a lib/libmycal* /lib` : `/lib`에 `lib/libmycal*` 복사
    * **`/etc/ld.so.conf` 파일에 `/home/willtek/work/lib` 작성 후 `ldconfig` 명령**
      * `vi` 혹은 편집기를 이용해 `/etc/ld.so.conf` 열기
      * `/home/willtek/work/lib` 작성
      * `ldconfig` 명령
      * `vi` 사용법 : `sudo vi /etc/ld.so.conf` → 키보드에서 `i` 눌러 `insert` 모드 진입 → 내용 수정 후 `ESC` → `:wq` + `Enter`

---

## 4과 파일 입출력

* CPU 동작 → 가상 메모리 access
* 가상 메모리 :
  * User 공간 : `heap`, `stack` 등
  * 커널 공간 : `deviceDriver`, `OS` 등
* 커널

* <img width="1266" height="918" alt="image" src="https://github.com/user-attachments/assets/f00bf78b-4f8e-4b41-a78d-021b7f71a137" />


### 저수준 파일 입출력

* **시스템 콜**을 이용해 커널에 접근
  * `open`, `close`,`read`, `write`,`ioctl`,`fcntl`,`lseek`
  * 파일 접근 매체로 파일 식별자(`int`) 사용

### 파일 식별자

* 프로세스 별 열려 있는 파일의 고유 번호
  * `fd = open("a.txt", O_RDWR);`
  * `0`, `1`, `2` : 표준 입출력 ← 실제 장치는 상황에 따라 다름
  * 한 프로세스가 동일 파일을 여러 번 열거나, 여러 프로세스가 파일 하나를 동시에 열 수 있음
  * 디바이스 드라이버, 파이프, 소켓 등도 파일 식별자를 통해 파일처럼 액세스됨

### 저수준 파일 입출력 함수

* **`int open`**
  * 기능 : 파일 열기
  * 리턴 : 성공 시 파일 식별자를, 에러 시 `errno` 설정 후 `-1`을 리턴
  * `Pathname` : 파일 이름 ← 절대 경로와 상대 경로 모두 가능
  * **flags** :
    * 파일 접근 모드
    * 파일 생성 플래그
    * 파일 상태 플래그
    * 각 비트는 `OR` 연산 가능
    * 파일 접근 모드는 필수이므로 반드시 다음 중 하나를 선택해야 함
      * **파일 접근 방식**
        * `O_RDONLY` : 읽기 전용
        * `O_WRONLY` : 쓰기 전용
        * `O_RDWR` : 읽기 쓰기 모두 가능
      * **파일 생성 플래그**
        * `O_CREAT` : 파일이 존재하지 않으면 새로 생성함
        * `O_CREAT | O_EXCL` : 파일이 존재하면 에러를 리턴
        * `O_NONBLOCK` : Nonblocking 모드로 열기
        * `O_TRUNK` : 기존 내용을 모두 지우고 파일 길이 초기화
        * `Nonblocking` : sleep을 하지 않음 | 동작 중 지연 발생 시 에러 리턴
  * **mode** :
    * 파일이 새로 생성되는 경우에만 유효
    * 파일 접근 권한을 설정함
    * 개별 설정 시 **`USR(소유자)`** / **`GRP(소유자 그룹)`** / **`OTH(이외의 사용자)`**
    * `S_IRWXU` : `00700` - 소유자가 읽기, 쓰기, 실행 가능
    * `S_IRWXG` : `00070` - 소유 그룹이 읽기, 쓰기, 실행 가능
    * `S_IRWXO` : `00007` - 이외의 사용자 읽기, 쓰기, 실행 가능
    * `S_IRUSR | S_IWUSR | S_IXUSR` : `00700` - 소유자가 읽기, 쓰기, 실행 가능
    * `S_IRGRP | S_IWGRP | S_IXGRP` : `00070` - 소유 그룹이 읽기, 쓰기, 실행 가능
    * `S_IROTH | S_IWOTH | S_IXOTH` : `00007` - 이외의 사용자 읽기, 쓰기, 실행 가능

* **`int read`**
  * 기능 : 파일로부터 데이터를 읽음
  * 리턴 : 성공 시 읽은 데이터의 바이트 수를, 에러 시 `errno` 설정 후 `-1`을 리턴
    * 읽은 데이터의 바이트 수는 `count`보다 작을 수 있고 `0`일 수도 있음 → 파일 끝인 경우 `0`을 리턴
    * 데이터 중간에 파일 끝인 경우 `count` 수는 시작 위치 부터 NULL 값 까지 읽은 곳을 반환
    * `BLOCK_SIZE`, `0`, `-1`, `< BLOCK_SIZE`
  * `fd` : 파일 식별자
  * `buf` : 읽은 데이터를 저장할 버퍼의 주소
  * `count` : 읽을 데이터의 바이트 수 → 읽고자 하는 데이터의 최대 값을 의미함
  * `read` 실행 시 버퍼에 데이터 입력

* **`int write`**
  * 기능 : 파일에 데이터를 씀
  * 리턴 : 성공 시 쓴 데이터의 바이트 수를, 에러 시 `errno` 설정 후 `-1`을 리턴
    * 쓴 데이터의 바이트 수는 `count`보다 작을 수 있고 `0`일 수 있음 → 아무 것도 쓰지 못한 경우 `0`을 리턴
  * `fd` : 파일 식별자
  * `buf` : 쓸 데이터를 저장한 버퍼의 주소
  * `count` : 쓸 데이터의 바이트 수 → 쓰고자 하는 데이터의 최대 값을 의미함

* **`int close`**
  * 기능 : 파일 닫기
  * 리턴 : 성공 시 `0`을, 에러 시 `errno` 설정 후 `-1` 리턴
  * `fd` : 파일 식별자

### 고수준 파일 입출력
* 유저 공간 함수를 활용해 표준 I/O 라이브러리를 통해 커널로 접근하는 방식
* 이전에 사용했던 저수준 파일 입출력이 표준 I/O에 존재
* 파일 접근 매체는 파일 스트림(``**FILE *형**`)
* 관련 함수는 fopen, fwrite, fread 등이 있음
* 디바이스 제어를 할 때는 저수준 / 단순 파일 입출력은 고수준
  → 고수준으로 할 시 커널을 한 번만 호출
  → 디바이스는 실시간이 필요하여 고수준 사용 시 지연 발생
* void* : 정해진 타입이 없어 어떠한 데이터 타입도 가능

<img width="644" height="445" alt="image" src="https://github.com/user-attachments/assets/9621754a-1c4d-4899-8789-bd2d94ce48ce" />

### 고수준 파일 입출력 함수

#### 2. `fopen()`

```c
FILE *fopen(const char *path, const char *mode);
```

| 항목 | 내용 |
|---|---|
| 기능 | 파일 스트림 열기 |
| 리턴 | 성공 시 파일 스트림 주소(`FILE *`), 에러 시 `errno` 설정 후 `NULL` 리턴 |
| path | 파일 이름 (절대 경로, 상대 경로 모두 가능) |
| mode | 문자열로 지정하며 `"r"`, `"r+"`, `"w"`, `"w+"`, `"a"`, `"a+"` 중 하나 사용 |

#### mode별 설명

| mode | 읽기 | 쓰기 | 파일이 없으면 | 파일이 있으면 | 초기 위치 |
|---|:-:|:-:|---|---|---|
| `"r"` | O | X | 실패 (`NULL`) | 그대로 유지 | 파일 처음 |
| `"r+"` | O | O | 실패 (`NULL`) | 그대로 유지 | 파일 처음 |
| `"w"` | X | O | 새로 생성 | 내용 삭제 (길이 0) | 파일 처음 |
| `"w+"` | O | O | 새로 생성 | 내용 삭제 (길이 0) | 파일 처음 |
| `"a"` | X | O | 새로 생성 | 그대로 유지 | 파일 끝 |
| `"a+"` | O | O | 새로 생성 | 그대로 유지 | 읽기는 처음, 쓰기는 항상 끝 |

- **`"r"` (read)**: 읽기 전용입니다. 이미 있는 파일을 읽을 때 사용합니다.
- **`"r+"`**: 읽기와 쓰기 모두 가능하며 기존 내용은 보존됩니다. 쓰면 현재 위치의 내용을 덮어씁니다.
- **`"w"` (write)**: 쓰기 전용입니다. 기존 파일이 있으면 내용을 모두 지우므로 주의해야 합니다.
- **`"w+"`**: `"w"`와 같이 내용을 지우고 시작하지만, 쓴 내용을 다시 읽을 수도 있습니다.
- **`"a"` (append)**: 덧붙이기 전용입니다. 모든 쓰기는 파일 끝에 추가되어 기존 내용이 보존됩니다. 로그 파일에 주로 사용합니다.
- **`"a+"`**: 읽기와 덧붙이기가 가능합니다. `fseek()`로 위치를 옮겨 읽을 수는 있지만, 쓰기는 위치와 관계없이 항상 파일 끝에 추가됩니다.

> **참고**
> - `"+"`가 붙은 모드에서 읽기와 쓰기를 번갈아 할 때는 그 사이에 `fflush()`나 `fseek()` 등을 호출해야 합니다.
> - `"rb"`, `"wb"`처럼 `b`(binary)를 붙일 수 있습니다. Linux/Unix에서는 텍스트와 바이너리를 구분하지 않아 효과가 없지만, Windows에서는 줄바꿈 변환 여부가 달라집니다.

---

#### 2. `fclose()`

```c
int fclose(FILE *stream);
```

| 항목 | 내용 |
|---|---|
| 기능 | 파일 스트림 닫기 |
| 리턴 | 성공 시 `0`, 에러 시 `errno` 설정 후 `EOF(-1)` 리턴 |

> **참고**: `fclose()`는 닫기 전에 내부 버퍼에 남은 데이터를 파일에 기록(flush)합니다. 앞에서 본 것처럼 `fwrite()`한 데이터가 버퍼에만 남아 있을 수 있으므로, 파일을 다 쓴 뒤에는 반드시 `fclose()`를 호출해야 합니다.

#### 3. `fread()`

```c
size_t fread(void *ptr, size_t size, size_t nmemb, FILE *stream);
```

| 항목 | 내용 |
|---|---|
| 기능 | 파일 스트림에서 읽기 |
| 리턴 | 성공 시 `nmemb`를, 에러 또는 파일의 끝(EOF)일 때 `nmemb` 미만의 정수 리턴 |
| ptr | 읽은 데이터를 저장할 버퍼 주소 (`void *`이므로 어떤 타입이든 가능) |
| size | 한 아이템의 바이트 수 |
| nmemb | 아이템의 개수 |
| stream | 읽을 파일 스트림 |
| 총 읽을 Byte  | size * nmemb |

> ⚠️ 리턴 값만으로는 **에러**인지 **파일의 끝**인지 구분할 수 없으므로 `feof()` 또는 `ferror()`를 사용해야 합니다.

### 리턴 값 예시 (38바이트 파일)

| 호출 | size | nmemb | 리턴 | 결과 | 실제 읽은 바이트 |
|---|:-:|:-:|:-:|---|---|
| `fread(buf, 10, 3, fp)` | 10 | 3 | **3** | 성공 | 30B |
| `fread(buf, 10, 3, fp)` | 10 | 3 | **2** | 에러 또는 EOF | 20B ~ 29B |
| `fread(buf, 10, 4, fp)` | 10 | 4 | **3** | EOF | 30B ~ 39B (이 경우 38B) |

- **첫 번째 경우**: 10바이트 아이템 3개(30B)를 요청했고, 파일이 38B이므로 모두 읽을 수 있어 `nmemb`와 같은 **3**을 리턴합니다. 성공입니다.
- **두 번째 경우**: 같은 요청이지만 **2**가 리턴됐다면 요청보다 적게 읽은 것이므로 중간에 에러가 났거나 파일 끝에 도달한 것입니다. 리턴 값 2는 **완전한 아이템 2개**를 읽었다는 뜻이므로 실제로 읽은 양은 20B 이상 29B 이하입니다.
- **세 번째 경우**: 40B(10×4)를 요청했지만 파일은 38B뿐입니다. 완전한 아이템은 3개(30B)이고 나머지 8B는 아이템 하나를 채우지 못하므로 **3**이 리턴됩니다. 이때 버퍼에는 38B가 들어있지만, 남은 8B는 리턴 값에 포함되지 않습니다.

> `fread()`는 **바이트 수가 아니라 완전히 읽은 아이템의 개수**를 리턴합니다. 끝에 일부만 읽힌 아이템은 개수에 포함되지 않으므로, 정확한 바이트 수가 필요하면 `size`를 1로 두고 `nmemb`에 바이트 수를 넣는 방식(`fread(buf, 1, 40, fp)` → 38 리턴)을 사용합니다.

#### 에러와 EOF 구분하기

```c
size_t n = fread(buf, 10, 4, fp);
if (n < 4) {
    if (feof(fp))
        printf("파일의 끝 도달 (%zu개 읽음)\n", n);
    else if (ferror(fp))
        perror("fread");
}
```

---

#### 4. `fwrite()`

```c
size_t fwrite(const void *ptr, size_t size, size_t nmemb, FILE *stream);
```

| 항목 | 내용 |
|---|---|
| 기능 | 파일 스트림에 쓰기 |
| 리턴 | 성공 시 `nmemb`를, 에러 시 `nmemb` 미만의 정수 리턴 |
| ptr | 쓸 데이터가 담긴 버퍼 주소 (`const`이므로 내용을 변경하지 않음) |
| size | 한 아이템의 바이트 수 |
| nmemb | 아이템의 개수 |
| stream | 쓸 파일 스트림 |
| 총 쓰기 할 Byte  | size * nmemb |

> 쓰기에는 EOF 개념이 없으므로 `nmemb` 미만이 리턴되면 에러입니다.

---

#### 5. 주의 사항

#### ☑ `fread()`와 `fwrite()`의 리턴 타입은 `size_t`

`size_t`는 **부호 없는(unsigned)** 정수 타입이므로 음수를 리턴할 수 없습니다. 그래서 에러를 `-1`로 알릴 수 없고, "`nmemb`보다 작은 값"으로 실패를 표현합니다.

### ✚ `read()`/`write()`의 리턴 타입 `ssize_t`와의 차이

| 구분 | `fread()` / `fwrite()` | `read()` / `write()` |
|---|---|---|
| 리턴 타입 | `size_t` (부호 없음) | `ssize_t` (부호 있음) |
| 리턴 단위 | 아이템 개수 | 바이트 수 |
| 에러 표시 | `nmemb` 미만 리턴 | `-1` 리턴 |
| EOF 표시 | `nmemb` 미만 리턴 | `0` 리턴 |
| 에러/EOF 구분 | `feof()`, `ferror()` 필요 | 리턴 값만으로 구분 가능 |

저수준 함수는 `ssize_t`(signed size_t)를 사용하므로 `-1`로 에러를 알릴 수 있고, `0`은 EOF를 의미하므로 리턴 값만으로 상황을 판단할 수 있습니다. 반면 고수준 함수는 음수를 쓸 수 없어 별도의 함수로 확인해야 합니다.


## 5과. 프로세스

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
- PID 1은 root 소유라서 `sudo`가 필요합니다.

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
