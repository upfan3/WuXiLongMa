# 项目编码规则

## 中文编码

本项目源文件使用 **GBK 编码**（非 UTF-8）。

修改任何 `.cpp`、`.h` 文件时，**必须使用 Bash + Python 脚本操作**，显式指定 `encoding='gbk'` 读写文件。

**禁止**使用 Edit 工具编辑本项目文件 —— Edit 内部按 UTF-8 处理，会损坏 GBK 中文注释。

### 安全操作模板

```bash
cd "c:/Users/huang/Desktop/工作/项目/智能一体化备电/gdh52c0_d" && python -c "
with open('user/目标文件.cpp', 'r', encoding='gbk') as f:
    content = f.read()
# ... 修改 content ...
with open('user/目标文件.cpp', 'w', encoding='gbk') as f:
    f.write(content)
print('OK')
"
```

如果 git 中有原始版本，修改前可先用 `git checkout -- <file>` 恢复。
