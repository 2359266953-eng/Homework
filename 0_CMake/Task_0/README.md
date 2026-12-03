1.修改的内容有：先是在CMakeListstxt中把自己的CMake版本声明为最低版本
            再按照要求声明了名称为point_stats的项目，并设定LANGUAGES 为CXX

            然后开启编译命令导出

            最后构建好程序analyzer

2.终端操作：
        1. cd ~ //回到主目录
        2. git clone https://github.com/2359266953-eng/Homework.git //把作业复制到我自己的github里
        3. cd ~/Homework/0_CMake/Task_0  //进入这次作业的目录中
        4. code . //打开作业
        5. cmake -S . -b build //	配置工程。-S . 指定从当前目录读取 CMakeLists.txt，-B build 指定把生成的构建文件放进 build/。
        6. cmake --build build --target analyzer //编译并链接。按刚生成的规则构建 analyzer 目标。
        7. ./build/analyzer //运行程序，得到正确结果

3.遇到的问题和困难：
        1.不熟悉github的用法，一开始不知道怎么把作业弄到自己的github里
        2.配置CMakeLists.txt时记不住格式，看着上课时拍得照片比着写的
        3.终端操作生疏，配置和编译的过程比着写的