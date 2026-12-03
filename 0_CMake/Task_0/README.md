# 基础题 
## 1.修改的内容有：
            先是在CMakeListstxt中把自己的CMake版本声明为最低版本
            再按照要求声明了名称为point_stats的项目，并设定LANGUAGES 为CXX

            然后开启编译命令导出

            最后构建好程序analyzer

## 2.终端操作：
        1. cd ~ //回到主目录
        2. git clone https://github.com/2359266953-eng/Homework.git //把作业复制到我自己的github里
        3. cd ~/Homework/0_CMake/Task_0  //进入这次作业的目录中
        4. code . //打开作业
        5. cmake -S . -b build //	配置工程。-S . 指定从当前目录读取 CMakeLists.txt，-B build 指定把生成的构建文件放进 build/。
        6. cmake --build build --target analyzer //编译并链接。按刚生成的规则构建 analyzer 目标。
        7. ./build/analyzer //运行程序，得到正确结果

## 3.遇到的问题和困难：
        1.不熟悉github的用法，一开始不知道怎么把作业弄到自己的github里
        2.配置CMakeLists.txt时记不住格式，看着上课时拍得照片比着写的
        3.终端操作生疏，一些操作都是问的AI，配置和编译的过程是比着写的
# 附加题
## 1.修改的内容：
        补充了静态库，并且按照关系图做好了链接
        修改了anal所需yzer程序并且补充了validator,并且进行链接静态库

## 2.终端操作：
        1. cd ~/Homework/0_CMake/Task_0 //进入作业目录
        2. cmake -S . -B build //配置 -S 指定从当前目录读取(/Homework/0_CMake/Task_0)  -B build 指定把生成的构建文件放入build_中
        3. cmake --build build //编译并链接三个静态库和两个程序
        4. ./build analyzer 运行analyzer程序
        5. ./build validator 运行validator程序

## 3.遇到的问题与困难：
        1.英语单词拼写错误。。。。
        2.还是记不太住终端操作的一些指令，作业如何上传github不太会，  提交作业遇到了一些问题，指令不会加上错误不知道错在那，还是看着AI弄的
        3.感觉比做基础作业时更顺手一些，适应中ing