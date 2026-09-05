
> **我现在到底想查什么 → 应该用哪个命令 → 输出怎么看 → 下一步为什么这么做。**

刚刚我们其实已经完整走了一遍很标准的 macOS 磁盘排查流程。我把它整理成一套你以后自己能用的“命令行磁盘诊断方法”。

# 0.指令速查
```bash
# ① 我还剩多少空间？
df -h /System/Volumes/Data

# ② 我的某个目录有多大？
du -sh 路径

# ③ 这个目录下面谁最大？
du -sh 路径/* 2>/dev/null | sort -h | tail -20

# ④ 再进入最大的目录
du -sh 更深一层/* 2>/dev/null | sort -h | tail -20

# ⑤ 看 swap
sysctl vm.swapusage

# ⑥ 看 USB 设备
system_profiler SPUSBDataType

# ⑦ 看物理/逻辑磁盘
diskutil list

# ⑧ 看 Docker 空间
docker system df

# ⑨ 安全清开发缓存
pip cache purge
npm cache clean --force
brew cleanup -s
docker builder prune -f

```

```bash
df -h /System/Volumes/Data
du -sh ~/Library/Caches
du -sh ~/Library/* 2>/dev/null | sort -h | tail -20
du -sh ~/Library/Application\ Support
du -sh "$HOME/Library/Application Support"

du -sh ~/Library/Containers/com.tencent.xinWeChat/* \
2>/dev/null | sort -h | tail -20

diskutil list

system_profiler SPUSBDataType

sysctl vm.swapusage

tmutil listlocalsnapshots /
diskutil apfs listSnapshots /

pip cache purge
npm cache clean --force
brew cleanup -s
docker builder prune -f

docker system df
docker version
docker builder prune -f
```

# 1. 先建立整个地图

以后遇到：

> “我 Mac 怎么又满了？”

不要马上删文件，而是按照：

```text
第一层：整块磁盘还剩多少？
        ↓
第二层：哪个大目录占空间？
        ↓
第三层：这个目录里面谁最大？
        ↓
第四层：它是缓存，还是用户数据？
        ↓
第五层：选择对应的安全清理方法
        ↓
第六层：重新检查空间
```

刚才我们所有命令其实都在这条链上。

---

# 2. `df`：先看“整块盘还有多少空间”

运行：

```bash
df -h /System/Volumes/Data
```

输出：

```text
Filesystem     Size   Used   Avail
/dev/disk3s5   228Gi  159Gi  40Gi
```

理解三个字段：

| 字段      | 意思     |
| ------- | ------ |
| `Size`  | 总容量    |
| `Used`  | 已经用了多少 |
| `Avail` | 还能用多少  |

所以你最应该盯：

```text
Avail
```

例如：

```text
Avail = 40Gi
```

就是：

> 我还能往 SSD 里面放大约 40GiB。

### `df` 是什么意思？

`df` 可以理解成：

> **disk free**

也就是：

> “磁盘还剩多少？”

而：

```bash
-h
```

的 `h` 是：

> **human readable**

否则电脑可能给你：

```text
41943040 blocks
```

你看了想打人。

加上 `-h` 后变成：

```text
40Gi
```

所以你以后看到：

```bash
df -h
```

脑子里直接翻译成：

> **用人能看懂的方式告诉我磁盘用了多少。**

---

# 3. `du`：查“某个目录到底有多大”

这个是今天最重要的命令。

比如：

```bash
du -sh ~/Library/Caches
```

你得到了：

```text
16G    /Users/huangbeichen/Library/Caches
```

`du` 可以理解成：

> **disk usage**

也就是：

> “这个文件/目录用了多少磁盘。”

所以：

```text
df = 看整块硬盘
du = 看具体文件夹
```

这是第一个必须形成肌肉记忆的区别。

---

## `du -sh` 每个东西是什么意思？

```bash
du -sh ~/Library/Caches
```

拆开：

```text
du
```

查看 disk usage。

```text
-s
```

summary：

> 不把里面几千个文件全部打印出来，只告诉我总数。

```text
-h
```

human readable：

> 显示 16G，而不是一串 block 数字。

所以：

```bash
du -sh 某个目录
```

你以后可以直接翻译成：

> **告诉我这个目录总共多大。**

比如：

```bash
du -sh ~/.cache
```

```bash
du -sh ~/.npm
```

```bash
du -sh ~/Library/Caches
```

```bash
du -sh /Applications/Docker.app
```

完全是同一种语法。

---

# 4. 今天最神的一招：把一个大文件夹“拆开”

例如我们发现：

```text
~/Library
```

很大。

于是运行：

```bash
du -sh ~/Library/* 2>/dev/null | sort -h | tail -20
```

这一串第一次看确实像黑魔法。

其实拆开以后特别简单：

```bash
du -sh ~/Library/*
```

意思：

> 看 `Library` 下面**每个一级子目录**有多大。

这里：

```text
*
```

叫通配符 wildcard。

意思是：

> 所有东西。

所以：

```text
~/Library/*
```

相当于：

```text
~/Library/Caches
~/Library/Containers
~/Library/Application Support
~/Library/Developer
……
```

全部。

---

# 5. `|` 是整个命令行世界最重要的思想之一

刚才：

```bash
du -sh ~/Library/* | sort -h
```

这个：

```text
|
```

叫 **pipe，管道**。

意思是：

> 把左边程序的输出，交给右边程序继续处理。

所以：

```text
du
↓
得到一堆：
24G Containers
16G Caches
18G Application Support
...
↓
交给 sort
↓
按照大小排序
```

这其实非常像你写 Python：

```python
data = du(...)
result = sort(data)
```

Unix 更喜欢写成：

```bash
du ... | sort ...
```

也就是一条数据流水线。

---

# 6. `sort -h`：按容量排序

例如：

```bash
du -sh ~/Library/* | sort -h
```

`sort`：

> 排序。

`-h`：

> 理解 `KB / MB / GB` 这些 human readable 单位。

否则字符串排序可能很蠢。

于是：

```text
20M
400M
1.2G
13G
24G
```

按真正的大小排序。

---

# 7. `tail -20`：我只看最大的 20 个

刚才：

```bash
du -sh ~/Library/* | sort -h | tail -20
```

前面已经从：

> 小 → 大

排好了。

那么：

```bash
tail -20
```

就是：

> 给我最后 20 行。

最后 20 行自然就是最大的 20 个。

所以这整条命令：

```bash
du -sh ~/Library/* 2>/dev/null | sort -h | tail -20
```

你以后不要记成一串字符。

要读成一句中文：

> **检查 Library 下所有一级目录的大小 → 忽略权限报错 → 按容量排序 → 只显示最大的 20 个。**

一下就懂了。

---

# 8. `2>/dev/null` 到底是什么鬼？

比如：

```bash
du -sh ~/Library/* 2>/dev/null
```

有些目录 macOS 不允许普通用户读取。

本来会出现：

```text
Permission denied
Operation not permitted
```

这里：

```text
2>
```

表示：

> 把错误输出 stderr 重定向。

而：

```text
/dev/null
```

是 Unix 世界著名的“黑洞”。

任何东西扔进去直接消失。

因此：

```bash
2>/dev/null
```

就是：

> **报错别烦我，扔垃圾桶。**

注意：

它**没有解决错误**。

只是：

> 不显示错误。

这个区别很重要。

---

# 9. 路径为什么一会儿 `~` 一会儿 `/`？

你经常看到：

```bash
~/.cache
```

这个：

```text
~
```

代表：

> 当前用户的 Home 目录。

在你的电脑上：

```text
~
```

等价于：

```text
/Users/huangbeichen
```

所以：

```bash
du -sh ~/.cache
```

实际上是：

```bash
du -sh /Users/huangbeichen/.cache
```

`.` 开头通常意味着隐藏文件。

所以：

```text
.cache
.npm
.vscode
.git
```

Finder 默认可能不直接展示。

---

# 10. 路径里有空格为什么这么怪？

例如：

```text
Application Support
```

Shell 默认认为空格意味着：

> 下一个参数。

所以不能随便：

```bash
du ~/Library/Application Support
```

因为它会理解成两个东西：

```text
~/Library/Application
Support
```

解决办法有两个。

用反斜杠：

```bash
du -sh ~/Library/Application\ Support
```

或者直接引号：

```bash
du -sh "$HOME/Library/Application Support"
```

我个人建议你逐渐习惯第二种。

尤其路径复杂的时候更清楚。

---

# 11. “剥洋葱”是今天真正应该学会的方法

我们发现：

```text
Containers = 24GB
```

于是：

```bash
du -sh ~/Library/Containers/* 2>/dev/null | sort -h | tail -20
```

发现：

```text
13G com.tencent.xinWeChat
```

继续：

```bash
du -sh ~/Library/Containers/com.tencent.xinWeChat/* \
2>/dev/null | sort -h | tail -20
```

发现：

```text
13G Data
```

继续：

```text
Data
↓
Documents
↓
xwechat_files
```

这就是完整的排查思想：

```text
24GB Containers
        ↓
13GB WeChat
        ↓
13GB Data
        ↓
13GB Documents
        ↓
13GB xwechat_files
```

你根本不需要什么“神奇磁盘软件”。

就是：

> **看到最大的 → 进去 → 再看最大的 → 继续进去。**

这就是 Linux/macOS 非常经典的磁盘排障方法。

---

# 12. `diskutil list`：看“电脑识别到了哪些磁盘”

前面查 Philips 外盘时用了：

```bash
diskutil list
```

这个不是看空间大小，而是看：

> **macOS 当前认为电脑上有哪些 disk device。**

例如：

```text
/dev/disk0 (internal, physical)
```

内置 SSD。

```text
/dev/disk6 (external, physical)
```

外置物理磁盘。

而：

```text
/dev/disk4 (disk image)
```

只是磁盘镜像。

所以当时 Philips：

```text
system_profiler 能看到 USB
但 diskutil 没 disk6
```

意味着：

> USB 层知道设备存在，但存储层没有成功初始化成磁盘。

这就是为什么 `diskutil list` 很有用。

---

# 13. `system_profiler SPUSBDataType`：看 USB 硬件层

这条：

```bash
system_profiler SPUSBDataType
```

是在问：

> macOS，现在 USB 总线上到底挂了些什么？

所以我们看到：

```text
USB 3.1 Bus
    ↓
USB2.0 HUB
    ↓
PHILIPS
```

甚至还有：

```text
Current Required: 500mA
Current Available: 500mA
```

它和：

```bash
diskutil list
```

是上下两层：

```text
system_profiler
USB 硬件层
      ↓
diskutil
磁盘设备层
      ↓
文件系统
      ↓
Finder
```

所以以后外盘打不开：

```bash
system_profiler SPUSBDataType
diskutil list
```

这俩就是基础组合拳。

---

# 14. `sysctl vm.swapusage`：查 Mac 偷偷拿了多少 SSD 当内存

你之前：

```bash
sysctl vm.swapusage
```

看到：

```text
used = 13970MB
```

后来变成：

```text
used = 1895MB
```

这里：

```text
sysctl
```

是读取/控制某些内核参数的工具。

而：

```text
vm.swapusage
```

就是：

> virtual memory 的 swap 使用情况。

所以这条可以直接记：

```bash
sysctl vm.swapusage
```

=

> **我现在用了多少交换内存？**

尤其你的 8GB Mac 很值得偶尔看看。

---

# 15. Snapshot 的两个查看命令

我们还运行了：

```bash
tmutil listlocalsnapshots /
```

这是：

> 查看 Time Machine 本地 snapshots。

以及：

```bash
diskutil apfs listSnapshots /
```

这是：

> 查看 APFS 层面的 snapshot。

注意这两条主要用于**看**。

不要看到 Snapshot 就觉得：

> 垃圾！删！

系统更新也会创建 Snapshot。

你当时看到：

```text
com.apple.os.update...
```

就是系统更新相关的，不应该乱动。

---

# 16. 清缓存，优先使用“软件自己的命令”

这是另一个非常重要的原则。

例如 pip：

```bash
pip cache purge
```

不要上来：

```bash
rm -rf ~/.cache/pip
```

虽然很多时候结果差不多，但：

> **官方清理命令优先。**

npm：

```bash
npm cache clean --force
```

Homebrew：

```bash
brew cleanup -s
```

Docker build cache：

```bash
docker builder prune -f
```

这些命令都是：

> 软件自己知道哪些东西能安全扔。

比我们瞎删目录稳。

---

# 17. `rm -rf` 是你必须敬畏的命令

你今天看到很多：

```bash
rm -rf 某个目录
```

拆开：

```text
rm
```

remove。

```text
-r
```

recursive：

> 文件夹里面还有文件夹，也全部递归删除。

```text
-f
```

force：

> 不要反复问我确认。

合起来：

```bash
rm -rf
```

基本就是：

> **把这个目录连根拔起，不跟我废话。**

所以这是非常危险的。

例如：

```bash
rm -rf ~/Library/Containers/com.tencent.xinWeChat
```

可能直接给你的微信本地数据办葬礼。

所以你现在可以形成一个原则：

> **看见 `rm -rf`，执行前必须知道这个完整路径里面是什么。**

---

# 18. 为什么我更喜欢先 `mv` 到垃圾桶？

Docker 那次我们没有直接：

```bash
rm -rf in_progress
```

而是：

```bash
mv \
"$HOME/Library/Application Support/com.docker.install/in_progress" \
"$HOME/.Trash/docker-install-in-progress"
```

`mv` 是：

> move。

也就是移动文件。

所以我们相当于：

```text
Docker 更新文件
        ↓
移到垃圾桶
        ↓
启动 Docker 测试
        ↓
Docker 正常
        ↓
再真正删除
```

这个操作特别适合：

> **“我 95% 确定没用了，但还有 5% 不放心。”**

比 `rm -rf` 优雅多了。

---

# 19. Docker 今天你学到的几个命令

查看 Docker 占多少空间：

```bash
docker system df
```

类似：

> Docker 自己的 `df`。

看：

```text
Images
Containers
Volumes
Build Cache
```

清 Build Cache：

```bash
docker builder prune -f
```

查看 Docker 客户端和服务端状态：

```bash
docker version
```

于是今天我们验证：

```text
Docker Desktop 能启动
Client ✅
Server ✅
Images ✅
Volumes ✅
```

所以才敢处理那个更新副本。

---

# 20. 以后你可以直接套这套“磁盘急救 SOP”

我给你压缩成一个真正可以记住的版本：

```bash
# ① 我还剩多少空间？
df -h /System/Volumes/Data

# ② 我的某个目录有多大？
du -sh 路径

# ③ 这个目录下面谁最大？
du -sh 路径/* 2>/dev/null | sort -h | tail -20

# ④ 再进入最大的目录
du -sh 更深一层/* 2>/dev/null | sort -h | tail -20

# ⑤ 看 swap
sysctl vm.swapusage

# ⑥ 看 USB 设备
system_profiler SPUSBDataType

# ⑦ 看物理/逻辑磁盘
diskutil list

# ⑧ 看 Docker 空间
docker system df

# ⑨ 安全清开发缓存
pip cache purge
npm cache clean --force
brew cleanup -s
docker builder prune -f
```

真正的核心其实只有三个命令模式：

```text
df
→ 整块盘

du
→ 一个目录

du ... | sort ... | tail ...
→ 找一个目录里的大户
```

掌握这三个以后，你以后基本不会再面对：

> “系统数据 100GB，我不知道去哪了。”

而会变成：

```text
系统数据大
↓
df 看总体
↓
du 查 Library
↓
Containers 24GB
↓
继续 du
↓
WeChat 13GB
↓
继续 du
↓
xwechat_files 13GB
↓
判断：用户数据，不能乱删
```

这其实已经不是“背命令”了。

你是在使用 Unix 的核心思想：

> **小工具各做一件事，然后用 pipe 把它们组合成数据处理流水线。**

甚至你今天这句：

```bash
du -sh ~/Library/* 2>/dev/null | sort -h | tail -20
```

已经是一个非常典型的小型 Unix pipeline 了。以后你学 Linux、服务器、Docker、后端、DevOps，这个思维会反复出现。
