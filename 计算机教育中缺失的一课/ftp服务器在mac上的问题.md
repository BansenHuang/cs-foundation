# ftp服务器在mac上的问题

此文件记录mac如何连接老式ftp服务器并下载文件。

对于将课程资料上传至ftp服务器的课程情况有较大作用。



## 简单方案

打开访达，按command+K，选择对应的服务器名称，输入用户名和密码，连接进入对应的宗卷，里面就存着服务器里的文件。



## 替代方案

按 command+空格 打开终端，输入terminal，回车。可以考虑进入想保存文件的文件夹，待会下载文件的路径就在当前路径下。

### 下载工具

```bash
brew install lftp
```

然后在终端输入：

```bash
lftp -u 用户名,密码 ftp地址
```

此命令执行成功后，会成功进入ftp服务器。

逐条输入：

```bash
set ftp:ssl-allow no
set ftp:charset GBK
set file:charset UTF-8
```

以上命令用于关闭 SSL，防止嫌服务器证书太老、密钥太弱；确保文件名和文件正常显示。

```bash
ls
```

以上查看文件名是否显示正常。如果正常，根据需求选择性输入：

下载所有文件：

```bash
mirror /
```

下载某个文件or文件夹：

```bash
mirror /远程名 ./本地目录
```

退出ftp服务器：

```bash
exit
```

然后按回车，就回到本地了。