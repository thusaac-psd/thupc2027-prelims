# THUPC 2027 初赛

本仓库公开了 2027 年清华大学学生程序设计竞赛暨高校邀请赛（THUPC 2027）初赛的最终榜单、全部题目以及所有队伍的提交代码。

本次初赛于 2026 年 12 月 13 日 11:00 至 16:00（北京时间）举行，并于 15:00 起封榜。比赛采用 ICPC 赛制，共设 13 道题目，每次错误提交计罚时 20 分钟。共有 846 支队伍报名参赛，其中 758 支队伍进行了提交，提交总数为 10,207 次。全部提交均由 [Broccoli](https://github.com/thusaac-psd/broccoli) 评测平台完成评测。

## 仓库内容

- [`ranklist/`](ranklist/)：解除封榜后的最终榜单，分别以 [表格](ranklist/README.md)、CSV 和 JSON 三种格式提供。
- [`problems/`](problems/)：各题的题面 PDF，其中 [`statements.pdf`](problems/statements.pdf) 为完整的题面册。此外，每道题目录下的 `problem.json` 记录了该题的时间、空间限制及各测试点分值；E 题另附交互器，F、J、M 三题另附 checker 源码。
- [`code/`](code/)：比赛期间的全部提交代码，按 `code/<题号>/<队伍账号>/<提交编号>_<评测结果>.cpp` 的方式存放（Python 提交的扩展名为 `.py`）。
- [`submissions.csv`](submissions.csv)：完整的提交记录，每行对应一次提交，包含提交时间、评测结果、运行时间、内存占用以及对应源代码的路径。其中 `minute` 一列表示自比赛开始起经过的分钟数。
- [`stats/`](stats/)：提交情况的统计数据，详见 [`stats/README.md`](stats/README.md)。
- [`announcements.md`](announcements.md)：比赛期间发布的公告以及公开回复的答疑。

## 说明

仓库中的队伍仅以比赛账号（`thupcNNN`）和报名时填写的队名标识，不包含选手姓名、学校等个人信息。所有代码均按提交时的原样公开，其著作权归各参赛选手所有，仅供学习与交流使用。

如对数据有疑问，或希望撤下本队的代码，请发送邮件至 office@thusaac.com，我们将尽快处理。
