# 项目需要的软件
```
menuconfig needs:
bison
flex

nemu needs:
SDL2 ( we need libsdl2-dev )
readline ( we need libreadline-dev )

AM needs:
g++-riscv64-linux-gnu ( 随后请根据 PA2.2 相关的指导, 用sudo修改相关的库代码, 来通过rv32的编译 )

npc needs:

optional:
bear ( for clangd )
ccache
```

# "一生一芯"工程项目

这是"一生一芯"的工程项目. 通过运行
```bash
bash init.sh subproject-name
```
进行初始化, 具体请参考[实验讲义][lecture note].

[lecture note]: https://ysyx.oscc.cc/docs/

