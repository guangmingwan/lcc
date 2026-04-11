---
title: '译文: Say hello to x64 Assembly 汇总'
date: 2016-08-18 20:17:29
categories: style
tags: [summary, 'Say hello to x64 Assembly', translation]
---

这里，可以找到 Say hello to x64 Assembly 系列的文章：

* [介绍](/2016/08/translation-Say-hello-to-x64-Assembly-part-1/) / [原文](http://0xax.blogspot.com/2014/08/say-hello-to-x64-assembly-part-1.html)
* [主要概念](/2016/08/translation-Say-hello-to-x64-Assembly-part-2/) / [原文](http://0xax.blogspot.com/2014/09/say-hello-to-x64-assembly-part-2.html)
* [堆栈](/2016/08/translation-Say-hello-to-x64-Assembly-part-3/) / [原文](http://0xax.blogspot.com/2014/09/say-hello-to-x64-assembly-part-3.html)
* [字符串](/2016/08/translation-Say-hello-to-x64-Assembly-part-4/) / [原文](http://0xax.blogspot.com/2014/11/say-hello-to-x64-assembly-part-4.html)
* [预处理](/2016/08/translation-Say-hello-to-x64-Assembly-part-5/) / [原文](http://0xax.blogspot.com/2014/11/say-hello-to-x8664-assembly-part-5.html)
* [AT & T 语法](/2016/08/translation-Say-hello-to-x64-Assembly-part-6/) / [原文](http://0xax.blogspot.com/2014/12/say-hello-to-x8664-assembly-part-6.html)
* [C + asm](/2016/08/translation-Say-hello-to-x64-Assembly-part-7/) / [原文](http://0xax.blogspot.com/2014/12/say-hello-to-x8664-assembly-part-7.html)
* [浮点数](/2016/08/translation-Say-hello-to-x64-Assembly-part-8/) / [原文](http://0xax.blogspot.com/2014/12/say-hello-to-x8664-assembly-part-8.html)

后记：

其实找到这系列文章已三月有余，一直念念不忘，虽已学完《计算机组成原理》、阅读《Intel 微处理器》一百余页，仍觉得还是读一遍为妙。念读书不认真，尤为英文，遂译之...译一遍终归是有收获，想到了许多不曾想到的问题。也看得出，作者前半部分写得很用心，后面却不尽人意；但对于当初的目标 -- *深入一些，从汇编的角度分析他们*，也的确够了。想学汇编已经很久了，这系列文章算是我的起点，不是终点。曾经在上学期期末读了百余页《Intel 微处理器》，我想我会复习一遍，然后继续，当然也会在此记录下我的笔记。

也许问：学了这些有什么用呢？我既不关心硬件，也对反汇编没有兴趣，编译型语言只有课堂上学习的 C、而且已经很久很久没用过了。今年年初，[Gentoo](https://gentoo.org/)安装了数十遍，它让我学会了如何解决各种引导问题；我同样想深入一些，看一看 x86 架构的处理器是怎样启动的，[这篇文章](https://xinqiu.gitbooks.io/linux-insides-cn/content/Booting/linux-bootstrap-1.html)给了我答案，然而并看不懂，恰好此页提供了本系列文章的一个入口 ~ 为啥不为未来的课程存储知识呢？也可以看到，今年八月份的文章有两篇关于 iptables 的 -- 为维护社区服务器所学，可学完并没有啥感觉，便有了翻译期间利用腾讯云部署各种 VPN 来实践。的确有所收获，现在欠缺的只是响应的网络知识罢了。我想，学到的时候自然会有新的认知，而不是大写的懵。

古人云：行八百里者半九十。通过留言可以看出，相当一部分人看到前几篇是兴奋的，后面却没有什么人的足迹了，也许已经不需要讨论了。这并不是我的第一次翻译，早在上年的九月份，就在尝试翻译文档。可这的确是第一次我翻译出完整的文章，而且校对了一遍(不好意思的说，有点不认真)。我的英文并不好，CET-4 压线，CET-6 仅 300 多。英文不好与读懂否有联系吗？只不过是借口罢了，更别提那些英语不错的了。

相信自己，相信未来！
---
title: '译文: Say hello to x64 Assembly [part 1]'
date: 2016-08-11 23:45:49
categories: style
tags: ['Say hello to x64 Assembly', translation]
---

## 介绍

很容易写出这样简单的代码:

```c
#include <stdio.h>

int main(){
    int x = 10;
    int y = 100;
    printf("x + y = %d", x + y);
    return 0;
}
```

也很容易理解这段 C 代码做了什么事情。但是，在计算机的底层，这段代码是怎么工作的呢？并非每个人都可以回答这个问题，我也一样，尽管自己的高级语言写得很棒。因此我决定深入一些，从汇编的角度分析他们。我记录下我的学习过程，希望它有趣一些，也不仅仅是为了我自己。

## 准备

在开始之前，需要做一些准备工作。我使用 Ubuntu(Ubuntu 14.04.1 LTS 64 bit)系统，因此这些文章针对的是这个操作系统及体系。不同的 CPU 支持不同的指令集，使用的处理器为 *Intel Core i7 870 processor*，所有的代码也是为这个处理器写的。同时使用的是 [nasm](http://www.nasm.us/) 汇编工具。在 Ubuntu 上可以这样安装它:

```shell
$sudo apt-get install install nasm
```

nasm 的版本必须大于等于 2.0.0。我使用的 NASM 的版本为 2.10.09，于 2013.12.29 日编译完成。

译者注:

1. AMD64 架构的 CPU 是[向后兼容](https://zh.wikipedia.org/wiki/%E5%90%91%E4%B8%8B%E5%85%BC%E5%AE%B9)的，新的处理器会兼容旧的指令集。
2. 操作系统，是 Linux 系统应该没有问题。这是因为系统函数的原因，并不兼容 Windows，包括 Mac。
3. 使用 Emacs 的童鞋，原文有相应的配置文件，并没有翻译。

## x64 语法

并不会介绍全部的语法，仅仅是关于本文所需要的。

通常，NASM 程序分为两个部分:

* data section  
* text section

data section 用于声明常量。常量在运行时并不会改变。你可以声明各种常量。声明 data section 部分的语法是这样的:

```nasm
section .data
```  

text section 部分用于写代码。这部分必须开始于 `global _start`，用来告诉内核这是程序执行的起点。

```nasm
section .text
global _start
_start:
```

注释以`;`符号开始。每一行 NASM 代码是这样组成的:

```nasm
[label:] instruction [operands] [; comment]
```

`[ ]`包含在内的字段可选。一条基本的 NASM 指令包含两个部分：指令名称 + 指令的操作数。比如：

```nasm
MOV COUNT, 48 ; COUNT = 48 -- 把48放入变量COUNT中
```

## Hello world

Hello World 的汇编代码长成这样:

```nasm
section .data
    msg db  "hello, world!"

section .text
    global _start
_start:
    mov     rax, 1
    mov     rdi, 1
    mov     rsi, msg
    mov     rdx, 13
    syscall
    mov     rax, 60
    mov     rdi, 0
    syscall
```

这可长得一点也不像`printf("Hello, world!")`。我们得需要好好的理解下。

1-2 行定义了 *data* section，令`msg = "Hello, world!"`。这样就可以在代码中使用常量了。接下来声明了 *text* section，由此进入程序。程序开始于第 7 行。我们已经知道`mov`指令了，但是，*rax*, *rdi* 这类又是什么鬼？ Wikipedia 上面是这样写的：

> 中央处理器（英语：Central Processing Unit，缩写：CPU），是计算机的主要设备之一，功能主要是解释计算机指令以及处理计算机软件中的数据。

那么，CPU 操作数据，那么它从哪里获取数据呢？首先想到的是内存，但是从内存里面存取数据需要的时间太长了，因此 CPU 拥有属于自己的内存空间，叫做__寄存器__。
![register](/images/16/08/redisters.png)
可是，什么时候使用 *rax, rdx...* 呢？

* rax -- 临时寄存器；当进行系统调用的时候(syscall)，rax 必须包含 syscall number
* rdx -- 存储传递给函数的第三个参数
* rdi -- 存储传递给函数的第一个参数
* rsi -- 指向传递给函数的第二个参数

换句话说，在汇编程序中，我们仅仅进行了一次`sys_write`系统调用。它长成这样：

```c
ssize_t sys_write(unsigned int fd, const char * buf, size_t count)
```

3 个参数:

* fd -- 文件描述符。0 代表标准输入，1 代表标准输出，2 代表标准错误。
* buf -- 字符数组指针，buf 存储的内容来自被指向的文件，fd 获得这些存储的内容。
* count -- 由文件写入字符数组的字节数。

译者注:
从 C 语言的角度理解，fd 是一个文件描述符，buf 是一个字符串指针，指向将要流向 fd 的内容，count 是这个字符串的长度，单位字节(bytes)。

我们知道了 *sys_write* 有三个参数，在系统调用表(syscall table)中的标号为 1。再回过头来看一看 Hello wrold 的执行。我们在 rax 寄存器中放入 1，它意味着我们使用 *sys_write*。下一行把 1 放入 rdi 寄存器，它代表 *syscall* 的第一个参数， 1 -- 标准输出。然后我们把指针 *msg* 放进 rsi 寄存器，它是 *sys_write* 的第二个参数 buf 的值。之后，我们传递了最后一个(第三个)参数(字符串的长度)给 rdx，这是 *sys_write* 的第三个参数。现在，*sys_write* 拥有了所有的参数，这样我们就可以在第 11 行调用 *sys_write* 函数了。我们就打印出来了 "Hello, world!"。现在，我们需要正确地退出程序。令 rax 寄存器存储 60，60 是 exit 的系统调用标号。传递 0 给 rdi 寄存器，它是错误代码，0 代表我们的程序正确地退出了。以上就是 "Hello World" 的全部解释。非常简单 :) 那么，让我们编译这段程序吧。比如，我们这段程序写在 *hello.asm* 文件中。

```makefile
$nasm -f elf64 -o hello.o hello.asm
$ld -o hello hello.o
```

之后，我们拥有了可执行文件 *hello*，可以这么执行它`./hello`。

## 结语

这是这系列文章第一部分。在下一节内容我们会见到一些运算。

## [原文](http://0xax.blogspot.com/2014/08/say-hello-to-x64-assembly-part-1.html) / [源码](https://github.com/0xAX/asm/tree/master/hello)

译者注:
从留言来看，不同体系的计算机编译 hello.asm 有不同的结果。

1. 对 IA32 体系(x86 指令集 32 位版本)而言，*sys_write* 的标号为 4，而不是 AMD64 体系(x86 指令集 64 位版本)的 1。[Linux System Call Table for x86](http://docs.cs.up.ac.za/programming/asm/derick_tut/syscalls.html) & [Linux System Call Table for x86_64](http://blog.rchapman.org/post/36801038863/linux-system-call-table-for-x86-64) 有说明。
2. Mac 的系统调用标号与 Linux 并不相同。PS: 其余的对话并看不懂。
3. 是否有疑问？接着看呗。
4. 如有错误，欢迎指证。
---
title: '译文: Say hello to x64 Assembly [part 2]'
date: 2016-08-12 23:12:04
categories: style
tags: ['Say hello to x64 Assembly', translation]
---

## 术语和概念

第一篇文章中，不少人抱怨内容并不清晰，这也是我为啥阐述一些术语的原因。

__寄存器(Register)__ -- 寄存器在处理器内部，它是很小的存储器。数据处理占处理器的大部分工作。处理器从内存中获取数据，但是它太慢了。这就是为啥处理器拥有自己的内部存储空间，它的名字是 - 寄存器。
__小端序(Little-endian)__ -- 可以把内存想象成一个大的数组。字节(bytes)存储在里面。每个地址存储一个内存“数组”的一部分元素。每一个元素是一个字节。举个例子，我们有 4 比特数据： *AA 56 AB FF* (译者注：十六进制表示，1 字节 = 8 比特，即 8 位二进制)。小端序是下面这样：

```log
0 FF
1 AB
2 56
3 AA
```

0, 1, 2, 3 是内存地址。
__大端序(Big-endian)__ -- 大端序存储字节的形式与小端序相反。因此小端序那个栗子，在大端序中是这样：

```log
0 AA
1 56
2 AB
3 FF
```

__系统调用(syscall)__ -- 它是一个方法：用户级别的程序利用操作系统做一些事情。有系统调用表(syscall table) - [在这](http://blog.rchapman.org/post/36801038863/linux-system-call-table-for-x86-64)。
__堆栈(stack)__ -- 处理器对寄存器的使用有严格的计数方式。堆栈是一块内存的连续区域，这块内存是可寻址的特殊寄存器，比如 RSP, SS, RIP 等。后面的章节会讨论它们。
__段(section)__ -- 每个汇编程序都是由若干段组成。有下列几种段：

* data -- 用于声明初始化的数据或常量
* bss -- 用于声明非初始化变量
* text -- 程序代码在这里

__通用寄存器(general-purpose Registers)__ -- 有十六种通用寄存器 - rax, rbx, rcx, rdx, rbp, rsp, rsi, rdi, r8, r9, r10, r11, r12, r13, r14, r15。

这里并不列出所有与汇编有关的术语和概念。后面的章节也会见到一些陌生的文字，也会有相应的说明。

## 数据形式(Data Type)

基本的数据形式包括字节(bytes)，字(words)，双字(doublewords)，四字(quadwords)，双四字(double quadwords)。一个字节等于八比特，一个字是二字节，一个双字为四字节，一个四字是八字节，双四字是十六字节(128比特)。
至于整数，分为两种：无符号整数与有符号整数。无符号整数是无符号二进制数字。范围为 0 - 255(无符号1字节)，0 - 65,535(无符号1字)，0 - 2^32 - 1(无符号1双字)，0 - 2^64 - 1(无符号1四字)。有符号整数呢，-128 - 127，–32,768 - +32,767，-2^31 - 2^31 - 1，-2^63 - 2^63 - 1。

译者注：从 Intel 8088 开始，一个字规定为二字节，尽管不断更新，为了保证向后兼容，还是未改变。相关知识在[这里](https://zh.wikipedia.org/wiki/%E5%AD%97_(%E8%AE%A1%E7%AE%97%E6%9C%BA))。

## 段(Sections)

每个汇编程序都由段组成，它可以是数据段(data section)，代码段(text section)，bss 段(Block Started by Symbol section)。下面是一个用来声明初始化常量的数据段：

```nasm
section .data
    num1:   equ 100
    num2:   equ 50
    msg:    db  "Sum is correct", 10
```

3 个常量，名字分别为 num1， num2， msg，值分别为 100，500，"Sum is correct", 10。但是，*db*, *equ* 这类又是什么呢？实际上，NASM 支持大量的伪指令：

```nasm
* DB, DW, DD, DQ, DT, DO, DY, DZ -- 他们被用于声明初始化数据。例如

;; 1h, 2h, 3h, 4h 初始化为 4 字节 -- h 代表 hex，十六进制
db 0x01,0x02,0x03,0x04

;; 0x12 0x34 初始化为 1 字
dw 0x1234
```

* RESB, RESW, RESD, RESQ, REST, RESO, RESY, RESZ -- 用于声明非初始化变量。
* INCBIN -- 包含额外的二进制文件。
* EQU -- 定义常量。比如：

```nasm
;; now one is 1
one equ 1
```

* TIMES -- 重复指令或数据(将在下一节描述)。

## 算术运算

一份算术指令的清单：

* SUB -- 减法
* ADD -- 整数相加
* MUL -- 无符号乘法
* IMUL -- 符号乘法
* DIV -- 无符号除法
* IDIV -- 符号除法
* INC -- 自增
* DEC -- 自减
* NEG -- 否定

## 控制流

通常，编程语言能够改变代码执行顺序(使用 if，case，goto 等)，汇编语言同样也可以。在这里我们将会看到他们。*cmp* 指令用于比较两个数值大小，它用在条件跳转指令(conditional jump instruction)旁做决定。比如：

```nasm
;; rax 与 50 相比较
cmp rax, 50
```

*cmp* 指令仅仅比较两个数大小，但不改变他们，也不根据比较结果做任何操作。比较后，若想执行的任何操作，有条件跳转指令来帮忙。它可以是下面的任意一种：

* JE -- 若相等
* JZ -- 若为 0
* JNE -- 若不为零
* JG -- 若第一个操作数大于第二个
* JGE -- 若第一个操作数大于等于第二个
* JA -- 与 JG 功能一样，但是用于无符号数比较
* JAE -- 与 JGE 功能一样，但是用于无符号数比较

例如，用 C 这样写的 if/else：

```c
if (rax != 50) {
    exit();
} else {
    right();
}
```

用汇编这样实现：

```nasm
;; 比较 rax 与 50 的大小
cmp rax, 50
;; 若 rax 不为 50 则执行 .exit
jne .exit
jmp .right
```

无条件跳转语句的语法：

```nasm
JMP label
```

例如：

```nasm
_start:
    ;; ....
    ;; 执行一段代码，然后跳转到 .exit
    ;; ....
    jmp .exit

.exit:
    mov rax, 60
    mov rdi, 0
    syscall
```

若 *_start* 标签后有一段可执行的代码，这段代码执行完后，控制会跳转到 *.exit* 标签，然后继续执行 *.exit* 后的代码。
无条件跳转经常用于循环中。循环会在后面的章节讲到。

## 例子

一个简单的例子：两数相加，他们的和与一个预先定义的数比较，若相等，会在屏幕上打印一些东西，不相等则退出。

```nasm
 ; 初始化 data section
section .data
    ; 定义常量
    num1:   equ 100
    num2:   equ 50
    ; 初始化信息
    msg:    db "Sum is correct\n"

section .text

    global _start

 ;; 入口
_start:
    ; rax 赋值为 num1 的值
    mov rax, num1
    ; rbx 赋值为 num2 的值
    mov rbx, num2
    ; rax 与 rbx 相加，值存至 rax
    add rax, rbx
    ; rax 与 150 比较
    cmp rax, 150
    ; 若 rax 与 150 不相等，跳转至 .exit 标签
    jne .exit
    ; 若相等，跳转至 .rightSum 标签
    jmp .rightSum

; 若 sum 正确则打印信息
.rightSum:
    ;; write syscall
    mov rax, 1
    ;; file descritor, standard output
    mov rdi, 1
    ;; message address
    mov rsi, msg
    ;; length of message
    mov rdx, 15
    ;; call write syscall
    syscall
    ; exit from program
    jmp .exit

; 退出程序
.exit:
    ; exit syscall
    mov rax, 60
    ; exit
    mov rdi, 0
    ; call exit syscall
    syscall
```

译者注: 第七行代码并不正确。程序编译、链接之后，结果为`Sum is correct\`，并且没有换行。原文的评论也有提及。

1. 一个方法是改为`msg: db "Sum is correct\n"`。
2. 另一个方法是：`msg: db "Sum is correct", 10`。这是作者托管在 GitHub 代码网站上的自己的[实现](https://github.com/0xAX/asm/blob/master/sum/sum.asm)。[这](http://geekswithblogs.net/MarkPearl/archive/2011/04/13/more-nasm.aspx)是附带的链接，并没有看懂。)

这段程序做了这些事情：date section 里有 2 常量 *num1*, *num2*，变量 *msg* 值为 "Sum is correct\n"。第十四行为程序的入口。我们把 *num1, num2* 的值赋给通用寄存器 *rax*, *rbx*，然后使用 *add* 指令求和。*add* 会计算出 *rax* 与 *rbx* 的值，再把值放进 *rax*。这样，*rax* 保存的就是 *num1* 与 *num2* 相加的结果了。
num1 与 num2 相加，结果为150。那我们再看看 *cmp* 做了什么。*rax* 与 150 比较之后，程序会检查比较的结果：若 *rax* 与 150 不相等(jne 那行)，跳转到 *.exit*；若相等则跳转至 *.rightSum*。
接下来是俩 label：*.exit* 和 *.rightSum*。*.exit* 中，*rax* 赋值为 60，它是 exit 的系统调用标号，*rdi* 赋值为0， 它是退出码(exit code)。第二个 *.rightSum* 则非常简单，打印字符串 *Sum is correct\n*。若不了解他们，看一看[这篇](/2016/08/translation-Say-hello-to-x64-Assembly-part-1/)吧。

## 结语

这系列文章的第二篇。若有疑问，留言呗~

## [原文](http://0xax.blogspot.com/2014/09/say-hello-to-x64-assembly-part-2.html) / [源码](https://github.com/0xAX/asm/tree/master/sum)
---
title: '译文: Say hello to x64 Assembly [part 3]'
date: 2016-08-14 00:46:08
categories: style
tags: ['Say hello to x64 Assembly', translation]
---

## 堆栈(Stack)

这是 Say hello to x64 Assembly 系列的第三篇，有关于堆栈的部分。堆栈是寄存器的特殊区域，它的原理为后入先出(LIFO. Last Input, First Output)。

中央处理器中有 16 个通用寄存器用于存储临时数据，他们为 RAX, RBX, RCX, RDX, RDI, RSI RBP, RSP, 与 R8 - R15。但这对海量的程序来说，这太少了。因此计算机把数据存储到堆栈中。堆栈这么使用：调用一个函数的之前，把当前的地址返回，这个地址会被复制到堆栈中。函数执行结束后，地址复制到指令计数器(commands counter, RIP)中，程序接着函数后的地址继续执行。
例如：

```nasm
global _start

section .text

_start:
    mov rax, 1
    call incRax
    cmp rax, 2
    jne exit
    ;;
    ;; Do something
    ;;

incRax:
    inc rax
    ret
```

程序刚运行时，*rax* 赋值为 1。稍后调用了函数 *incRax*，使 *rax* 自增 1，此时 *rax* 值为 2。函数执行完后，从第 8 行处继续执行，在这里比较 *rax* 与 2 的大小。从 [System V AMD64 ABI](http://www.x86-64.org/documentation/abi.pdf) 中可知，通过寄存器可以传递给函数六个参数，这些寄存器是：

* rdi -- 第一个参数
* rsi -- 第二个
* rdx -- 第三个
* rcx -- 第四个
* r8 -- 第五个
* r9 -- 第六个

更多的参数则通过堆栈传递。若我们看到这样的代码：

```c
int foo(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    return (a1 + a2 - a3 - a4 + a5 - a6) * a7;
}
```

前六个参数会通过寄存器传递，但是第七个会通过堆栈传递。

注: System V AMD64 ABI 若无法打开，Google 之。

## 堆栈指针(Stack pointer)

十六个寄存器中，有两个特别有趣的 -- *RSP* 和 *RBP*。*RBP* 是基址寄存器，它指向堆栈的底部。*RSP* 是堆栈指针，指向当前堆栈的顶部。

## 指令

有俩与堆栈相关的指令：

* push argument -- 堆栈指针(RSP)自增一，同时存储 argument 的值至堆栈指针指向的地方。
* pop argument -- 从当前堆栈指针指向的地方复制数据至 argument。

举一个栗子：

```nasm
global _start

section .text

_start:
    mov rax,1
    mov rdx, 2
    push rax
    push rdx

    mov rax, [rsp + 8]

    ;;
    ;; Do something
    ;;
```

这儿，我们会看到我们把 1 放入了 *rax*，2 放入了 *rdx*。然后把这些寄存器的值放入堆栈。堆栈是后入现出的。因此，堆栈现在长成这样子：

```md

                             +--------------+
                             |              |
                             |              |
                             |              |
      +-----------+          +--------------+
      |   RSP     +--------->+      2       |
      +-----------+          +--------------+
                             |      1       |
                             +--------------+
                             |              |
                             |              |
                             |              |
                             |              |
                             |              |
                             |              |
                             |              |
                             +--------------+
```

稍后，我们从堆栈中复制一个值，这个值是这样获得的： 先获取堆栈顶端的地址(*rsp* 的值) addr，把 addr + 8，获得 address，address 存储的值即为复制的值。这番工作之后，*rax* 存储的值就是 1 了。

译者注：为什么地址要 +8 呢？结果还是 1？

1. x86 体系的堆栈是向下增长的~
2. 要知道，这是 64 位计算机，还按字节寻址。

## 栗子

一个简单的程序：接收命令中的两个参数，把他们相加，然后打印结果。

```nasm
section .data
    SYS_WRITE   equ 1
    STD_IN      equ 1
    SYS_EXIT    equ 60
    EXIT_CODE   equ 0

    NEW_LINE    db  0xa
    WRONG_ARGC  db  "Must be two command line argument", 0xa
```

先定义 .data section。这里面是 linux 系统调用(sys_write, sys_exit 等)的 4 个常量。两字符串：一个为换行标志，一个为错误信息。
下面是 .text section:

```nasm
section .text

    global  _start

_start:
    pop rcx
    cmp rcx, 3
    jne argcError

    add rsp, 8
    pop rsi
    call str_to_int

    mov r10, rax
    pop rsi
    call str_to_int
    mov r11, rax

    add r10, r11
```

*_start* latbel 中，第一个指令从堆栈获取值，再放入 *rcx* 寄存器。对了，命令中的那些参数呢？起始，他们已经保存到了堆栈中：

* [rsp] -- 指向堆栈顶端，存储的为参数的个数
* [rsp + 8] -- 存储 argv[0]
* [rsp + 16] -- 存储 argv[1]
* ...

现在，我们得到了命令行参数的数量，并把它放入了 *rcx*，然后与 3 比较，若不相等，则跳转到 *argcError*，打印错误信息：

```nasm
argcError:
    ;; sys_write syscall
    mov rax, 1
    ;; file descritor, standard output
    mov rdi, 1
    ;; message address
    mov rsi, WRONG_ARGC
    ;; length of message
    mov rdx, 34
    ;; call write syscall
    syscall
    ;; exit from program
    jmp exit
```

再返回到 *_start_*。我们仅仅传递两个参数进去，却为何与 3 比较呢？这太简单啦。第一个参数是程序的名字，之后所有的参数都是命令行输入、要传递给程序的参数。现在我们若传递了两个参数，那么就会到第 10 行继续执行。在这里，我们让 *rsp* 偏移了 8 个单位距离，这个地址保存的值是传入程序的第一个参数，使用 *pop* 把值放入 *rsi* 寄存器中，之后调用函数把字符转换为数字。先跳过 *str_to_int*。函数执行结束后，在 *rax* 寄存器中存放的就是转换后的数了，它也被保存在 *r10* 寄存器中。然后，我们又做了相同的事情，但这次，*r10* 寄存器换成了 *r11*。这些结束后，*r10* *r11* 两个寄存器已经分别保存了一个整数。可以把他们相加了，再把结果转换为字符串，并打印。这么做(这几行代码位于 `add r10, r11`之后)：

```nasm
    mov rax, r10
    ;; number counter
    xor r12, r12  ;; r12 置 0
    ;; convert to string
    jmp int_to_str
```

在这里，我们把命令行参数相加的结果过放入 *rax* 寄存器，令 *r12* 为 0，然后跳转到 *int_to_str*。现在基本的程序框架已经有了。我们已经知道如何打印字符串，让我们看一看 *str_to_int* 与 *int_to_str* 吧。

```nasm
str_to_int:
    xor rax, rax
    mov rcx, 10
next:
    cmp [rsi], byte 0
    je  return_str
    mov bl, [rsi]
    sub bl, 48
    mul rcx
    add rax, rbx
    inc rsi
    jmp next

return_str:
    ret
```

*str_to_int* 中，起初，我们令 *rax* 为 0，*rcx* 为 10。再看看 *next*：正如你看到的栗子那样(在第一次调用 *str_to_int* 之前)，我们把 *argv[1]* 从堆栈放入 *rsi*。现在需要把 *rsi* 的第一个字节 与 0 比较，这是因为我们返回的时候，每一个字符串总是以 NULL 符号结束。若非零则拷贝 *rsi* 的值到 *bl* 寄存器(一个字节大小)，然后减去 48。在 ASCII 码中，48 代表 0。减去 48 之后便可以得到字符串代表的整数值。然后把 *rax* 与 *rcx*(它的值为 10) 相乘，自增 *rsi* 来获取下一比特，继续循环。算法非常简单。举个栗子，若 *rsi* 指向 *'5' '7' '6' '\000'* 字符串序列，那么将会是下面的步骤：

```md
1. rax = 0
2. 获取第一个比特 -- 5，把它放入 rbx
3. rax * 10 --> rax = 0 * 10
4. rax = rax + rbx = 0 + 5
5. 获取第二个比特 -- 7，放入 rbx
6. rax * 10 --> rax = 5 * 10 = 50
7. 继续循环，直至 rsi 不为 \000
```

调用 *str_to_int* 后，我们得到了一个整数，存储在 *rax* 中。现在看一看 *int_to_str*:

```nasm
int_to_str:
    mov rdx, 0
    mov rbx, 10
    div rbx
    add rdx, 48
    add rdx, 0x0
    push rdx
    inc r12
    cmp rax, 0x0
    jne int_to_str
    jmp print
```

这里，我们把 0 放入 *rdx*、把 10 放入 *rbx* 后，执行除法，被除数为 *rbx*。若浏览过调用 *str_to_int* 之前的代码，我们会知道 *rax* 包含了一个整数 -- 两个命令行参数的和。使用这个指令(*div*)做除法运算，被除数 *rax*，除数为 *rbx*，余数存放进 *rdx*，商放在 *rax*。下一步，*rdx* 与 48 和 0x0 相加。与 48 相加，得到其 ASCII 编码，同时所有的字符串必须以 0x0 结束。之后，保存这个字符至堆栈中，*r12*(初始为 0，这是在 *_start* 中定义的)自增后，*rax* 与 0 比较。若比较结果为 0，它意味着整数转换为了字符串。这个算法的演示如下：比如一个整数 23

1. 123 / 10. rax = 12; rdx = 3
2. rdx + 48 = "3"
3. 把 "3" 丢进堆栈(push "3" to stack)
4. rax 与 0 比较，结果不为 0
5. 12 / 10. rax = 1; rdx = 2
6. rdx + "48" = "2"
7. 把 "2" 丢进堆栈(push "2" to stack)
8. rax 与 0 比较，若结果为 0 则结束函数，此时堆栈中便存储了 "2" "3" 等字符。

*int_to_str* 与 *str_to_int* 实现了整数与字符串的相互转换。现在字符串形式的两数之和保存在堆栈中。可以这样打印他们：

```nasm
print:
    ;;;; 计算数的长度
    mov rax, 1
    mul r12
    mov r12, 8
    mul r12
    mov rdx, rax
    ;;;;

    ;;;; print sum
    mov rax, SYS_WRITE
    mov rdi, STD_IN
    mov rsi, rsp
    ;; call sys_write
    syscall
    ;;;;

    jmp exit
```

我们已经知道怎样利用 *sys_write* 打印字符串了，但是这还是一个有趣的地方。我们必须计算字符串的长度。看一看 *int_to_str* 吧，每一次迭代后 *r12* 都自增一次，*r12* 的值肯定为参数和的字符个数啦。必须将它乘以 8(因为我们把每个字符都放进了堆栈)，这个值为我们需要打印的字符串长度。之后我们每次把 1 放入 *rax*(sys_write number)，1 放入 *rdi*(stdin -- 译者注: 似乎写错了唉，应该是 stdout)，指向堆栈顶端的指针放入 *rsi*(字符串的开始)。随后这样结束我们的程序：

```nasm
exit:
    mov rax, SYS_EXIT
    ;; exit code -- 原文这里错误
    mov rdi, EXIT_CODE
    syscall
```

恩，就这么多。

译者注: 写下我的疑惑及答案；恩，还包括一些留言。

1. 关于 *[mul](http://www.skywind.me/maker/intel.htm#810)* *[div](http://www.skywind.me/maker/intel.htm#400)* -- 依据我找到的资料，他们的语法形式就是那么奇怪。寻址方式应该都属于隐含寻址。  
2. 堆栈向上增长还是向下增长？ -- 的确是向下增长的~这样便可以理解`add   rsp, 8`的含义了。
3. 这是我的一个疑惑：text section 区域的 *str_to_int* 中，怎么执行了`mov rcx, 10`后就执行`cmp [rsi], byte 0`了呢？ -- 在 text section 区域，若没有遇到跳转指令，是按顺序执行的；这俩行之间的确没有跳转~至于`next:`，完全是打个 label，后面有`jmp next`呢。
4. `ret` -- 使用`ret`指令使处理器返回到被调用的地方继续执行。
5. `cmp [rsi], byte 0` -- [rsi]，代表对地址取值，rsi 的值为地址。这个`byte 0`：一个字节大小的 0，查 ASCII 码表，知为 NULL。
6. `bl` -- 看[第一节](https://vvl.me/2016/08/translation-Say-hello-to-x64-Assembly-part-1/#Hello-world)的[图](/images/16/08/redisters.png)。
7. `print:` 里面的 `mov r12, 8; mul r12` -- 加不加这俩指令，我在我的计算机上并没有看到区别。我是这样理解的：上一节 -- __堆栈(stack)__ -- 处理器对寄存器的使用有严格的计数方式。堆栈是__一块内存的连续区域__，这块内存是可寻址的特殊寄存器...x64 体系，寄存器位宽 64 bits，但是 ASCII 码只用 8 bits，x86 系列处理器是不会使用其余(64-8)比特的(恩，就是这么设计的，可以查到)。这样，打个比方，比如字符串 "22"，实际占用了 2*64 bits = 2*8*8 bits，可 2*8*6 bits 都是空的。[耸肩] 可我也不明白为啥去掉这俩指令也会正常运行。
8. (这也是在留言中提到却没回复的问题)`add rdx, 0x0`有什么含义？ -- 此篇翻译完之后，还是没有头绪~不知道就是不知道咯。

## 结语

此系列的第三篇~

## [原文](http://0xax.blogspot.com/2014/09/say-hello-to-x64-assembly-part-3.html) / [源码](https://github.com/0xAX/asm/tree/master/stack)
---
title: '译文: Say hello to x64 Assembly [part 4]'
date: 2016-08-14 00:46:08
categories: style
tags: ['Say hello to x64 Assembly', translation]
---

看一看一些字符串与字符串操作。

## 字符串反转(Reverse string)

既然谈论汇编语言，当然不能遗漏__字符串(string)__数据类型，通常来说，它就是我们使用单位字节长度的数组来构建字符串数据类型。写一些简单的栗子：我们将会定义字符串数据，反转他们后输出。这个例子非常简单，但也很有用，尤其学习一门新语言的时候。

```nasm
section .data
    SYS_WRITE equ 1
    STD_OUT   equ 1
    SYS_EXIT  equ 60
    EXIT_CODE equ 0

    NEW_LINE db 0xa
    INPUT    db "Hello world!"
```

四个常量：

* SYS_WRITE -- 'write' syscall number
* STD_OUT   -- 标准输出文件描述符(stdout file descriptor)
* SYS_EXIT  -- 'exit' syscall number
* EXIT_CODE -- exit code
定义了一些变量：
* NEW_LINE  -- 换行符号(\n)
* INPUT     -- 输入字符串

接下来为缓存(buffer)定义 **bss** 段，这里将会放入被反转的字符串：

```nasm
section .bss
    OUTPUT  resb  12
```

现在有了存放数据与缓存的地方，那么轮到放代码的 __text__ 段啦。以 **_start** 开始吧：

```nasm
_start:
    mov rsi, INPUT
    xor rcx, rcx
    cld
    mov rdi, $ + 15
    call calculateStrLength
    xor rax, rax
    xor rdi, rdi
    jmp reverseStr
```

这里是一些新的东西。看看他们怎么工作：在第二行先把 **INPUT** 的地址放入 *si* 寄存器。为了输出字符串，**rcx** 赋值为 0，它是计算字符串长度的计数器。第四行见到了 *cld* 操作符。它重置了 **df** 标志，使之为 0。因为稍后需要利用它计算字符串长度 -- 会遍历字符串中的字符，当 **df** 标志为 0 时，会从左到右处理字符。接下来调用了 **calculateStrLength** 函数。对了，遗忘了第五行的`mov rdi, $ + 15`，不用着急，会在稍后提到。先看一看 **calculateStrLength**：

```nasm
calculateStrLength:
    ;; check is it end of string
    cmp byte [rsi], 0
    ;; if yes exit from function
    je exitFromRoutine
    lodsb
    ;; push symbol to Stack
    push rax
    inc rcx
    ;; loop again
    jmp calculateStrLength
```

正如它的名字，这函数的功能是计算字符串的长度并把长度存储到 *rcx*。首先检查 *rsi* 是否为 0(NULL)，若为 0 则意味着计算结束。接下来是 *lodsb*，它仅仅把 1 字节放入了 **al** 寄存器(16 位寄存器 **ax** 的低 8 位)，并改变了 *rsi* 指针。当执行 **cld** 指令后，每次执行 **lodsb** 都会把 **rsi** 从左至右移动一字节(译者注：x86 体系是小端存储)，这样便可以移动字符了。之后，把 *rax* 放入堆栈，这样堆栈中便包含了字符串中的一个字符(**lodsb** 把一字节从 **si** 放入了 **al**，**al** 为 **rax** 的低 8 位)。我们怎能把字符放入堆栈呢？这必须得记得堆栈是怎么工作的：它的工作原理为 LIFO(后入先出)。我们把字符依次从 **si** 放入堆栈。这样，最后一个字符已定在堆栈的顶端。然后仅仅需要从堆栈从弹出(pop)字符，再写入 **OUTPUT** 缓存就行了。`push rax`后，自增了计数器(**rcx**)，循环执行这段代码。

把所有的字符放入堆栈后，跳转到 **exitFromRoutine**，再返回 **_start**。怎么做呢？有 **ret** 指令：

```nasm
exitFromRoutine:
    ;; return to _start
    ret
```

但是它并不会工作。为啥？这很诡异。要知道我们的确在 **_start** 中调用了 **calculateStrLength**.但是在调用的过程中究竟发生了什么呢？起初，所有函数参数从右至左放入了堆栈，之后返回了地址，它也放入了堆栈。因此函数在调用结束后知道从哪里返回。但是看一下 **calculateStrLength**，我们把符字符串中的字符都放入了堆栈，现在的堆栈顶部并不是要返回的地址，函数调用结束后当然不知道从哪里返回了。现在怎么办呢？先看一看前面被忽略的诡异的指令吧：

```nasm
    mov rdi, $ + 15
```

开始前：

* $ -- 返回一地址，这地址是这条汇编语句在内存中的位置
* $$ -- 也返回一地址，这地址为当前段(section)的起点

利用`mov rdi, $ + 15`我们便得到了一个地址，但为啥加了 15？我们需要知道 **calculateStrLength** 的下一条语句的地址。现在看一看使用 objdump(译者注：反汇编工具) 查看文件后的结果吧：

```log
$objdump -D reverse

reverse:     file format elf64-x86-64

Disassembly of section .text:

00000000004000b0 <_start>:
  4000b0:   48 be 41 01 60 00 00    movabs $0x600141,%rsi
  4000b7:   00 00 00
  4000ba:   48 31 c9                xor    %rcx,%rcx
  4000bd:   fc                      cld
  4000be:   48 bf cd 00 40 00 00    movabs $0x4000cd,%rdi
  4000c5:   00 00 00
  4000c8:   e8 08 00 00 00          callq  4000d5 <calculateStrLength>
  4000cd:   48 31 c0                xor    %rax,%rax
  4000d0:   48 31 ff                xor    %rdi,%rdi
  4000d3:   eb 0e                   jmp    4000e3 <reverseStr>
```

瞧，第十二行(`mov rdi, $ + 15`)的命令占用了 10 字节(译者注：C8h-BEh=10)，第 16 行调用函数占用了 5 字节(译者注：CDh-C8h=5)，加在一起不就是 15 字节？这地址就是我们需要的返回地址。这样便可以把 *rdi* 的值抛进堆栈，再从函数中返回至 **_start**：

```nasm
exitFromRoutine:
    ;; push return address to stack again
    push rdi
    ;; return to _start
    ret
```

调用 **calculateStrLength** 后，**rax** 和 **rdi** 都写入了 0，之后跳转到 **reverseStr**。它是这样的：

```nasm
reverseStr:
    cmp rcx, 0
    je printResult
    pop rax
    mov [OUTPUT + rdi], rax
    dec rcx
    inc rdi
    jmp reverseStr
```

这里我们检查了我们的字符串计数器，若为零则表示我们已经把所有的字符写入了缓存，现在可以打印了。不为零就从堆栈中弹出字符，放入 **rax**，再写入 **OUTPUT** 缓存。之后自增 **rdi** ，移动到 **OUTPUT** 缓存的下一个位置，同时自字符串长度计数器自减，程序跳转到开始处。

执行完 **reverseStr** 后，就已经把字符串反转了，反转后的字符串存放在 **OUTPUT** 缓存中。该用新的一行输出他们了：

```nasm
printResult:
    mov rdx, rdi
    mov rax, 1
    mov rdi, 1
    mov rsi, OUTPUT
    syscall
    jmp printNewLine

printNewLine:
    mov rax, SYS_WRITE
    mov rdi, STD_OUT
    mov rsi, NEW_LINE
    mov rdx, 1
    syscall
    jmp exit
```

这样退出：

```nasm
exit:
    mov rax, SYS_EXIT
    mov rdi, EXIT_CODE
    syscall
```

就这么多，现在可以编译我们的程序了：

all:

```makefile
    nasm -g -f elf64 -o reverse.o reverse.asm
    ld -o reverse reverse.o

clean:
    rm reverse reverse.o
```

译者注：Makefile， GNU Make 工具使用的文件。

这是执行结果：

![part 4 run](/images/16/08/part-4-run.png)

## 字符串操作(String operations)

肯定有许多其他的字符串/比特(string/bytes)相关的指令操作啦：

* REP -- 当 rcx 不为零时重复执行
* MOVSB -- 拷贝一比特大小的字符(MOVSW, MOVSD 等)
* CMPSB -- 比特大小的字符比较
* SCASB -- 比特大小的字符输入
* STOSB -- 存储一比特大小的字符至某寄存器

## 结语

此系列第四篇。下一节谈论 nasm 的宏(macroses)。

## [原文](http://0xax.blogspot.com/2014/11/say-hello-to-x64-assembly-part-4.html) / [源码](https://github.com/0xAX/asm/tree/master/strings)

译者注:
看不懂/忘记一些命令？尤其是 REP / MOVSB 这些？为何不 Google 之？[Intel Assemble Instruction Set](http://www.skywind.me/maker/intel.htm) 的确是一个好地方。
---
title: '译文: Say hello to x64 Assembly [part 5]'
date: 2016-08-15 15:51:19
categories: style
tags: ['Say hello to x64 Assembly', translation]
---

Say hello to x86_64 Assembly 系列的第五篇，这篇会看到宏(macros)。但这与 x86_64 并没有关系，仅仅是 [nasm](http://nasm.us/) 这种汇编工具与其预处理的。若有兴趣的话可以接着阅读。

## 宏(Macros)

NASM 支持以下两种形式的宏：

* 单行(single-line)
* 多行(multiline)

所有单行定义的宏必须以`%define`开始，像下面的形式一样：

```nasm
%define macro_name(parameter) value
```

Nasm 宏的行为与 C 非常相似。比如，我们可以这样创建单行宏：

```nasm
%define argc rsp + 8
%define cliArg1 rsp + 24
```

之后可以在代码中这么使用他们：

```nasm
;;
;; argc 将会被 扩展为 rsp + 8 (argc will be expanded rsp + 8)
;;
mov rax, [argc]
cmp rax, 3
jne .mustBe3args
```

多行宏以`%macro`起始，以`%endmacro`结束。通常的形式是这样的：

```nasm
%macro number_of_parameters
    instruction
    instruction
    instruction
%endmacro
```

例如(译者注：1 代表参数的个数为 1)：

```nasm
%macro bootstrap 1
    push ebp
    mov ebp, esp
%endmacro
```

然后这样使用它：

```nasm
_start:
    bootstrap
```

再举几个 **PRINT** 宏的例子：

```nasm
%macro PRINT 1
    pusha
    pushf
    jmp %%astr
%%str   db %1, 0
%%strln equ $-%%str
%%astr: _syscall_write %%str, %%strln
popf
popa
%endmacro

%macro _sytcall_write 2
    mov rax, 1
    mov rdi, 1
    mov rsi, %%str
    mov rdx, %%strln
    syscall
%endmacro
```

让我们浏览一遍、懂得他们是怎样工作的：第一行定义了 PRINT 宏，参数为 1。之后利用 **pusha** 与 **pushf** 指令把所有数据与标志(flag, pushf 指令)入栈。然后跳向 **%%astr** 标签继续执行。注意到宏定义的所有的标签都以 **%%** 开始。现在转向 **_syscall_write** 宏，它的参数为 2。**_syscall_write** 是怎么执行的呢？是否还记得我们使用的 **write** 系统调用来打印字符至标准输出。它长成这样：

```nasm
;; write syscall number
mov rax, 1
;; file descriptor, standard output
mov rdi, 1
;; message address
mov rsi, msg
;; length of message
mov rdx, 14
;; call write syscall
syscall
```

在我们的 **_syscall_write** 宏中，我们先使用两条指令把 1 放入 rax(write system call number)与 rdi(stdout file descriptor)。之后把 **%%str** 放入 rsi 寄存器(指向字符串)，%%str 是局部标签，它获取 **PRINT** 宏的参数(要注意宏的参数可以使用 $parameter_number)，%%str 以 0 结束(每个字符串必须以 0 结束)。%%strln 为计算出的字符串的长度。最后进行了系统调用。

现在便可以这样使用它：

```nasm
label: PRINT "Hello World!"
```

## 有用的标准宏(Useful standard macros)

NASM 支持下列形式的标准宏：

`STRUC`

可以为数据指令(data structure)使用`STRUC`与`ENDSTRUC`。例如：

```nasm
struc person
    name: resb 10
    age:  resb 1
endstruc
```

现在可以这样为上面的指令创建一个实例：

```nasm
section .data
    p: istruc person
      at name db "name"
      at age  db 25
    iend

section .text

_start:
    mov rax, [p + person.name]
```

`%include`

可以 include 其他的汇编文件，然后跳转到这些文件中的某一行继续执行，或者调用其中的函数。

## 结语

...

译者罗嗦几句：感觉这结语没啥好翻译的，与前面都差不多；也并没学会宏，使用的话看还是再找些资料读吧。

## [原文](http://0xax.blogspot.com/2014/11/say-hello-to-x8664-assembly-part-5.html)
---
title: '译文: Say hello to x64 Assembly [part 6]'
date: 2016-08-16 20:08:19
categories: style
tags: ['Say hello to x64 Assembly', translation]
---

Say hello to x86_64 Assembly 系列的第六篇。这里会看一看 AT&T 汇编语法。先前我们使用的都是 [nasm](http://nasm.us/) 汇编工具，但也有其他不同语法的汇编工具，比如 [fasm](http://flatassembler.net/)，[yasm](http://yasm.tortall.net/)。接下的的部分我们会看到 gas(GNU 汇编工具)及其与 nasm 语法的不同之处。GCC 使用 GNU 汇编工具。因此若查看下列代码的汇编输出：

```c
#include <unistd.h>

int main(void){
    write(1, "Hello World\n", 15);
    return 0;
}
```

会看到这样的输出：

```gas
.file    "test.c"
.section    .rodata
.LC0:
.string "Hello World\n"
.text
.globl  main
.type   main, @function
main:
.LFB0:
.cfi_startproc
pushq   %rbp
.cfi_def_cfa_offset 16
.cfi_offset 6, -16
movq    %rsp, %rbp
.cfi_def_cfa_register 6
movl    $15, %edx
movl    $.LC0, %esi
movl    $1, %edi
call    write
movl    $0, %eax
popq    %rbp
.cfi_def_cfa 7, 8
ret
.cfi_endproc
.LFE0:
.size   main, .-main
.ident  "GCC: (Ubuntu 4.9.1-16ubuntu6) 4.9.1"
.section    .note.GNU-stack,"",@progbits
```

译者注：文件命名为 test.c，`$gcc -o test.s -S test.c`，可得之。

恩，看起来的确大不相同，接着看吧。

## AT&T 语法

###　段(Section)

我并不知道你的习惯是怎样的，但我的汇编程序通常起于段定义。一个简单的栗子：

```nasm
.data
    //
    // initialized data definition
    //
.text
    .globl _start

_start:
    //
    // main routine
    //
```

可以注意到两点微小的不同：

* 段定义起于 .symbol
* main routine 定义以`.globl`开始，并非我们使用 nasm 写的 `global`

gas 定义数据也使用不同的指令：

```gas
.section .data
    // 1 byte
    var1: .byte 10
    // 2 byte
    var2: .word 10
    // 4 byte
    var3: .int 10
    // 8 byte
    var4: .quad 10
    // 16 byte
    var5: .octa 10

    // 把字符串(不自动追加 NULL)放到连续的地址上
    str1: .asci "Hello world"
    // 同上面一样，但是字符串末尾存在 NULL
    str2: .asciz "Hello world"
    // Copy the characters in str to the object file -- (;_; 没明白
    str3: .string "Hello world"
```

### 操作数指令(Operands order)

使用 nasm 写汇编程序的时候，对数据操作有下列通用的语法：

```nasm
mov destination, source
```

而使用 GNU 汇编工具，顺序却相反：

```gas
mov source, destination
```

举个栗子：

```nasm
;;
;; nasm syntax
;;
mov rax, rcx

//
// gas syntax
//
mov %rcx, %rax
```

寄存器起始于 __%__ 标志；若使用立即数(direct operands)，需要使用 __$__。

```gas
movb $10, %rax
```

### 操作数字长与操作语法(Size of operands and operation syntax)

有时候需要指定操作数的字长，比如 64 位寄存器的第一个字节，使用下面的语法(译者注：这是 nasm 语法)：

```nasm
mov ax, word [rsi]
```

这是在 gas 中的一种操作方法。并不需要在操作数中定义大小，而是在指令中：

```gas
movw (%rsi), %ax
```

GNU 汇编工具的操作码有 6 种后缀：

* b -- 1 字节操作数
* w -- 2 字节操作数
* l -- 4 字节操作数
* q -- 8 字节操作数
* t -- 10 字节操作数
* o -- 16 字节操作数

这规则不仅仅用于 `mov` 指令，也用于所有类似于 addl, xorb, cmpw 等类似的指令。

### 内存访问(Memory access)

注意到在前面的 gas 栗子中使用了 **()** 代替了 nasm 栗子中的 **[]**。在 gas 中取消对值的访问(寻址)为 **(%rax)**，例如：

```gas
movq -8(%rbp), %rdi

movq 8(%rbp), %rdi

;; nasm

mov rdi, [rbp - 8]

mov rdi, [rbp + 8]
```

### 跳转(Jumps)

GNU 汇编工具支持下列的远程函数调用与跳转(far functions call and jumps)操作：

* lcal $section, $offset
  * 远程跳转(far jump) -- 跳转到一个指令，这个指令不在当前代码段(code segment)中，而是位于不同的段(segment)，也具有相同的特权等级，有时也被成为段间跳转(intersegment jump)。

### 注释(comments)

GNU 编译工具支持下面三种形式的注释：

* {%raw%}#{%endraw%} -- 单行注释
* // -- 单行注释
* {%raw%}/* */{%endraw%} -- 多行注释

## 结语

...

## [原文](http://0xax.blogspot.com/2014/12/say-hello-to-x8664-assembly-part-6.html)

译者的罗嗦：讲真，我也没看懂多少，我又没接触过 gas，撇嘴 =_= 意思应该差不多，因为我参考了[这](https://www.ibm.com/developerworks/cn/linux/l-assembly/)。
---
title: '译文: Say hello to x64 Assembly [part 7]'
date: 2016-08-17 15:39:10
categories: style
tags: ['Say hello to x64 Assembly', translation]
---

## C 与汇编的嵌套

Say hello to x86_64 Assembly 的第七篇咯，这里会看一下怎么在 C 中使用汇编。
事实上有三种方法：

* 在 C 中调用汇编(Call assembly routines from C code)
* 在汇编中调用 C(Call c routines from assembly code)
* 在 C 中使用内嵌汇编(Use inline assembly in C code)

下面写三个简单的 Hello world 程序来演示这些。

## 在 C 中调用汇编

```c
#include <string.h>

int main() {
    char* str = "Hello World\n";
    int len = strlen(str);
    printHelloWorld(str, len);
    return 0;
}
```

可以看到 C 代码中定义了两个变量：*Hello world* 字符串与其长度。接下来调用 **printHelloWorld** 这个汇编函数，并且把这两变量当作参数传递给了它。因为我们使用的是 x86_64 Linux 系统，所以必须知道 x86_64 Linux 是怎样传参的，这样我们便知道怎么写 **printHelloWorld** 了。当我们调用函数的时候，通过通过 rdi, rsi, rdx, rcx, r8, r9 六个通用寄存器传递前六个参数，其余的通过堆栈传递。这样我们便可以从 rdi 与 rsi 中获得前两个参数，从而进行系统调用，再通过 **ret** 指令返回：

```nasm
global printHelloWorld

section .text
printHelloWorld:
    ;; 1 arg
    mov r10, rdi
    ;; 2 arg
    mov r11, rsi
    ;; call write syscall
    mov rax 1
    mov rdi 1
    mov rsi r10
    mov rdx, r11
    syscall
    ret
```

OK，这么编译(Makefile 文件)：

```makefile
build:
    nasm -f elf64 -o casm.o casm.asm
    gcc casm.o casm.c -o casm
```

## 内嵌汇编

这方法允许在 C 中直接使用汇编代码，不过有特殊的语法。大概是这样的：

```nasm
asm [volatile] ("assembly code" : output operand: input operand : clobbeers);
```

在 gcc 的文档中，**volatile** 关键词：

> 典型的 asm 拓展语法的使用是操作输入来产生输出。然而，你的 asm 语法可能带来副作用。若这样的话，你可能需要使用 the volatile qualifier 来禁止某些优化。

每个操作数都由约束字符串修饰，他们在 C 表达式中被括号括起来。这里有一些约束规范：

* r -- 在通用寄存器中变量的值保持不变
* g -- 任何寄存器、内存或者立即数都被允许，除非那些寄存器并不是通用寄存器
* f -- 浮点寄存器
* m -- 内存操作数被允许操作任何种类的地址，这些地址都是一般机器支持的

hello world 是这样：

```c
#include <string.h>

int main() {
    char* str = "Hello World\n";
    long len = strlen(str);
    int ret = 0;

    __asm__("movq $1, %%rax \n\t"
            "movq $1, %%rdi \n\t"
            "movq %1, %%rsi \n\t"
            "movl %2, %%edx \n\t"
            "syscall"
            : "=g"(ret)
            : "g"(str), "g" (len));

    return 0;
}
```

同先前的栗子一样，内嵌汇编也定义了同样的两个变量。首先，正如平时写 Hello world 汇编程序一样，我们把 1 放入 **rax** 与 **rdi** 寄存器(写入系统调用标号与标准输出)。接下来对 **rsi** 与 **rdi** 做了相似的操作，但第一个操作数开始于 **%** 标志，而不是 **$**。这是因为 %1 代指的是 **str**，它是要输出的字符串，而字符串长度(**len**)则是 %2，这样我们便利用 %n 符号把 **str** 与 **len** 放入了 **rsi** 与 **sdi**，n 为 output operand。**%%** 为寄存器的前缀。

> 这是为了帮助 GCC 区分操作数与寄存器。操作数有单独的 % 前缀。

这么编译：

```makefile
build:
    gcc casm.c -o casm
```

关于 GCC 的所有内嵌汇编文档，可以在[这](http://www.ibiblio.org/gferg/ldp/GCC-Inline-Assembly-HOWTO.html)找到。

## 在汇编中调用 C

最后一部分。打印一个 Hello world 的函数：

```c
#include <stdio.h>

extern int print();

int print() {
    printf("Hello World\n");
    return 0;
}
```

可以在汇编代码中定义这个外部函数，然后正如先前文章中使用 **call** 指令一样调用它：

```nasm
global _start

extern print

section .text

_start:
    call print
    mov rax, 60
    mov rdi, 0
    syscall
```

编译：

```makefile
build:
    gcc -c casm.c -o c.o
    nasm -f elf64 casm -o casm.o
    ld -dynamic-linker /lib64/ld-linux-x86-64.so.2 -lc casm.o c.o -o casm
```

## 结语

...

## [原文](http://0xax.blogspot.com/2014/12/say-hello-to-x8664-assembly-part-7.html) / [源码](https://github.com/0xAX/asm/tree/master/casm)
---
title: '译文: Say hello to x64 Assembly [part 8]'
date: 2016-08-18 14:42:40
categories: style
tags: ['Say hello to x64 Assembly', translation]
---

## 浮点数(floating point numbers)

在这里会看到非整数在汇编中是怎样工作的。计算机中有一对与浮点数的工作有关的东西：

* [浮点运算器(FPU)](https://zh.wikipedia.org/wiki/%E6%B5%AE%E7%82%B9%E8%BF%90%E7%AE%97%E5%99%A8)  
* [SSE指令集](https://zh.wikipedia.org/wiki/SSE)

首先，我们看一下浮点数是怎么存储在内存中的。浮点数的类型有这么几种：

* 单精度(single-precision)
* 双精度(double-precision)
* 双精度拓展(double-extended precision)

Intel 的 *64-ia-32-architecture-software-developer-vol-1-manual* 中有这么一个描述：

> 这些数据类型的数据格式符合 <a href="https://zh.wikipedia.org/wiki/IEEE_754">IEEE Standard 754 </a> 对二进制浮点算术的规范。

单精度浮点数在内存中这么表示：

* 符号(sign) -- 1 比特
* 指数(exponent) -- 8 比特
* 尾数(mantissa) -- 23 比特

举个栗子吧，这么一个数：

---
sign | exponent | mantissa
--- | --- | ---
0 | 00001111 | 110000000000000000000000

指数是有符号的 8 比特数据，有符号整数范围为 -128 - 127，无符号整数则为 0 - 255。符号位为 0，表示的数为正，否则为负。指数若编码为 00001111b，十进制表示为 15；对单精度浮点数而言，指数的偏移量为 127，换句话说，实际的指数值应该这么得到： **eponent - 127**，或者 **15 - 127 = -112**。在尾数中，规约形式的浮点数的整数部分始终为 1，因此它被省略，只记录小数部分，因此尾数的二进制数实际上为 **1,110000000000000000000000**。这个数值十进制表示为：

```md
value = mantissa * 2^-112
```

双精度浮点数为 64 比特大小：

* 符号 -- 1 bit
* 指数 -- 11 bits
* 尾数 -- 52 bits

若转换为十进制，可以这么计算：

```md
value = (-1)^sign * (1 + mantissa / 2 ^ 52) * 2 ^ exponent - 1023)
```

双精度拓展为 80 比特：

* sign -- 1 bit
* exponent -- 15 bits
* mantissa -- 112 bit

更多信息在[这里](https://zh.wikipedia.org/wiki/IEEE_754)。

注：自己感觉作者说得不清。754 标准都差不多，以单精度实数为例：

```md
+------------+-------------------+----------------------+
| sign 1 bit |  exponent 8 bits  |   mantissa 23 bits   |
+------------+-------------------+----------------------+
```

一个单精度实数为 32 bits 大小。比特位使用情况如上图。符号为 0 代表正数，1 代表负数。指数使用移码表示，不过偏移量为 127 而不是通常的 128。尾数使用原码表示(忽略符号，或者叫浮点数绝对值的原码)，与[二进制科学计数法](https://zh.wikipedia.org/wiki/%E7%A7%91%E5%AD%A6%E8%AE%B0%E6%95%B0%E6%B3%95)形似，区别为：因整数部分始终为 1，被省略，尾数表示的是小数部分。

## x87 FPU

x87 浮点运算器(Floating-Point Unit, FPU)提供了高性能的浮点数运算。它支持浮点数、整数与压缩 BCD 整数类型与浮点处理算法。x87 提供了这些指令集：

* 数据传送指令(Data transfer instructions)
* 基本算术指令(Basic arithmetic instructions)
* 比较指令(Comparison instructions)
* 载入常量指令(Load constant instructions)
* 超越指令(Transcendental instructions)
* x87 FPU 控制指令(x87 FPU control instructions)

在这肯定不会看到 x87 提供的所有指令，想要获取更多的信息，*64-ia-32-architecture-software-developer-vol-1-manual Chapter 8* 欢迎您。这里有一对数据传输指令：

* FDL -- 载入浮点数
* FST -- 存储浮点数(在 ST(0) 寄存器)
* FSTP -- 存储浮点数与弹出(在 ST(0) 寄存器)

算术指令：

* FADD -- 浮点数加法运算
* FIADD -- 浮点数与整数加法运算
* FSUB -- 浮点数减法运算
* FISUB -- 浮点数减法，从浮点数中减去整数
* FABS -- 取浮点数绝对值
* FIMUL -- 浮点数与整数乘法
* FIDIV --  device integer and floating point(我猜，含义是除数为整数或浮点数)

FPU 有 10 字节大小的寄存器，这些寄存器构成一个环形堆栈。堆栈的顶端为寄存器 **ST(0)**，其余的寄存器为 ST(1), ST(2)...ST(7)。当使用浮点数的时候便会使用他们。例如：

```nasm
section .data
    x dw 1.0

fld dword  [x]
```

把 **x** 的值放入堆栈。x 可以为 32 bits, 64 bits, 80 bits。它的工作方式就像常用的堆栈一样。若用 **fld** 把另一个数 y 放入堆栈，x 的值会在 ST(1)，y 会在 ST(0)。FPU 指令可以使用这些寄存器，例如：

```nasm
;;
;; adds st0 value to st3 and saves it in st0
;;
fadd st0, st3

;;
;; adds x and y and saves it in st0
;;
fld dword [x]
fld dword [y]
fadd
```

这有个简单的栗子。我们知道圆的半径，求它的面积：

```nasm
extern printResult

section .data
    radius      dq 1.7
    result      dq  0

    SYS_EXIT    equ 60
    EXIT_CODE   equ 0

section .text
    global _start

_start:
    fld     qword [radius]
    fld     qword [radius]
    fmul

    fldpi
    fmul
    fstp    qword [result]

    mov     rax, 0
    movq    xmm0, [result]
    call    printResult

    mov     rax, SYS_EXIT
    mov     rdi, EXIT_CODE
    syscall
```

它是这么工作的：data section 里预定义了 radius(半径) 与 result，result 将会存储运算结果。接着是两个用于调用系统退出函数的常量。接下来是程序的入口 -- **_start**。使用 **fld** 指令把 radius 的值放入 **st0** 与 **st1**，并使用 **fmul** 使他们相乘。这样操作之后，在 **st0** 寄存器中便有了 radius 与 radius 相乘的结果。接着，使用 **fldpi** 指令载入 **π** 到 st0 寄存器，此时 radius*radius 的结果会在 st1 寄存器中。**fmul** 指令作用在 st0(值为 π) 与 st1(radius*radius 的结果)，结果会存放在 st0。好了，现在在 st0 寄存器中便有了圆型的面积，可以使用 **fstp** 指令把结果放入 **result** 了。下一部分是我们把结果传入 C 函数并调用它。还知道我们[先前](/2016/08/translation-Say-hello-to-x64-Assembly-part-7/#在汇编中调用-C)怎样在汇编中调用 C 函数吗？我们需要知道 x86_64 体系是怎样传参的，通常我们使用 rdi(arg1), rsi(arg2) 等传参，但是这里是浮点数。不过有这些特殊的寄存器： 由 [sse](https://zh.wikipedia.org/wiki/SSE)提供的 **xmm0 - xmm15**。首先我们需要把 **xmmN** 寄存器的序列号放入 rax(这里为 0)，之后把结果放入 **xmm0** 寄存器。现在，我们可以调用 C 函数来打印了：

```c
#include <stdio.h>

extern int printResult(double result);

int printResult(double result) {
    printf("Circle radius is - %f\n", result);
    return 0;
}
```

编译他们：

```makefile
build:
    gcc  -g -c circle_fpu_87c.c -o c.o
    nasm -f elf64 circle_fpu_87.asm -o circle_fpu_87.o
    ld   -dynamic-linker /lib64/ld-linux-x86-64.so.2 -lc circle_fpu_87.o  c.o -o testFloat1

clean:
    rm -rf *.o
    rm -rf testFloat1
```

执行：

![float fpu](/images/16/08/float_fpu.png)

## 结语

这是这系列文章的第八篇了。这里我们介绍了浮点数在汇编中是怎样使用的。

## [原文](http://0xax.blogspot.com/2014/12/say-hello-to-x8664-assembly-part-8.html) / [源码](https://github.com/0xAX/asm/tree/master/float)
