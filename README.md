# 东南大学网络空间安全课程资料

东南大学网络空间安全专业的课程作业、实验代码、实验报告与课程设计合集。

本仓库由五个课程仓库通过 `git subtree` 合并而来，保留各来源仓库 `main` 分支的提交历史。课程目录名称与本地 SEU 资料目录保持一致，各项目内部文件结构保持不变。

## 课程导航

| 课程目录 | 主要内容 | 环境与说明 |
| --- | --- | --- |
| [密码学实验](密码学实验/) | 密码学实验二，包含前端交互界面与后端密码学算法 | Vue、Node.js；启动方式见课程 README |
| [数据结构](数据结构/) | 18 个 C++ 作业，覆盖线性表、栈与队列、字符串、矩阵压缩、树、图和排序 | 各作业源文件按需独立编译运行 |
| [计算机组成原理实验](计算机组成原理实验/) | ALU、总线、寄存器、存储器、数据通路，以及实验报告与模板 | 原项目适配 Quartus II 9.1sp2 Web Edition，请保留内部相对路径 |
| [程序语言设计](程序语言设计/) | 薪资管理系统课程设计，包含职工工资信息的增删改查等功能 | 原项目使用 Qt 6.5.3、MinGW 64 bit、CMake |
| [操作系统实验](操作系统实验/) | 双系统安装、CPU 调度、生产者消费者、页面置换算法，以及实验文档 | 按实验选择 Linux 或 Windows 环境；部分结果使用 Python 绘图 |

## 使用方式

```bash
git clone https://github.com/Coke-Dispenser/SEU-CyberSE.git
cd SEU-CyberSE
```

一次克隆即可获得五门课程的资料。各课程独立使用，请进入对应目录查看原有 README、实验文档及工程配置；本仓库没有统一的构建或启动命令。

课程要求和作业内容可能随学年调整，请以当年的课程要求为准。

## 合并来源

| 当前目录 | 原仓库 |
| --- | --- |
| 密码学实验 | [SEU-Cryptography-Experiments](https://github.com/Coke-Dispenser/SEU-Cryptography-Experiments) |
| 数据结构 | [SEU-DS-Homework](https://github.com/Coke-Dispenser/SEU-DS-Homework) |
| 计算机组成原理实验 | [SEU-CO-Experiments](https://github.com/Coke-Dispenser/SEU-CO-Experiments) |
| 程序语言设计 | [SEU-LanguageCourseDesign-SalaryManagementSystem](https://github.com/Coke-Dispenser/SEU-LanguageCourseDesign-SalaryManagementSystem) |
| 操作系统实验 | [SEU-OS-Homework](https://github.com/Coke-Dispenser/SEU-OS-Homework) |

合并时未使用 `--squash`，原始提交及作者信息保留在 Git 历史中。旧提交中的路径仍为原仓库路径，课程目录前缀从合并提交开始出现。
