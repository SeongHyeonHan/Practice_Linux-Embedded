# 2과. Shell Script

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
  * `echo name: $name`과 동일, `${name}`형태로 더 자주 사용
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

* `source` : 스크립트가 현재 쉘에서 실행된다. 쉘 스크립트의 셔방을 무시하고 부모 프로세스에서 실행
* **특수 변수**
  * `$#` : 넘어온 옵션과 인자의 개수
  * `$0` : 명령 저장
  * `$1`, `$2` : 넘어온 인자를 순서대로 저장함
  * `$$` : 현재 프로세스의 ID
  * `$?` : 직전 명령의 반환 값을 저장 (명령 수행에 성공하면 `0` 반환 / 실패 시 `1` 이상의 값 반환)

---
#### GLOB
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

#### 명령 치환(command substitution)에 대해 조사 [`` `...` ``, `$(...)`]
* 특정 명령어를 먼저 실행한 후 그 표준 출력 결과를 다른 명령어의 인자나 변수 값으로 끼워 넣는 기능 ( = 명령어 출력 결과를 문자열로 반환한다 )
  * 사용 방법 : `$(명령어)` -> `Today=$(date +%F)` | `ls -la $(pwd)`
  * `"$(...)"` : `줄 바꿈`이나 `공백`이 있더라도 하나의 문자열로 유지
  * `$(...)` (따옴표 미사용 시) : `줄 바꿈`이나 `공백`을 기준으로 나뉘어 여러 인자가 전달될 수 있음 (와일드카드가 확장될 수 있다.)
  * `공백`이나 `줄 바꿈`이 있는 파일 명을 결과로 넘기면 문자열이 쪼개질 수 있으니 주의해야 한다.

#### 받은 인자에서 소문자들만 대문자로 바꾸어 출력하는 스크립트
```bash
#!/bin/bash
echo $1 | tr [:lower:] [:upper:] # POSIX 문자열 : 문자들의 집합하여 묶어놓은 Class
exit 0
```
