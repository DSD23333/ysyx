import re
import sys


def clean_objdump(input_file, output_file):
  # 匹配函数头标签的正则表达式，例如: 80000000 <_start>:
  func_label_pattern = re.compile(r'^[0-9a-fA-F]+\s+<.*>:$')

  try:
    with open(input_file, 'r', encoding='utf-8') as f_in:
      lines = f_in.readlines()
  except FileNotFoundError:
    print(f'错误：找不到原文件 "{input_file}"')
    sys.exit(1)

  cleaned_lines = []
  for line in lines:
    stripped = line.strip()

    # 1. 过滤掉空行
    if not stripped:
      continue
    # 2. 过滤掉文件格式信息行
    if 'file format' in stripped:
      continue
    # 3. 过滤掉反汇编段落头
    if stripped.startswith('Disassembly of section'):
      continue
    # 4. 过滤掉函数头符号行
    if func_label_pattern.match(stripped):
      continue

    # 只保留连续的指令行
    cleaned_lines.append(line)

  # 将处理后的内容写入新文件
  with open(output_file, 'w', encoding='utf-8') as f_out:
    f_out.writelines(cleaned_lines)


if __name__ == '__main__':
  # 检查命令行参数是否足够（sys.argv[0] 是脚本自身的名字）
  if len(sys.argv) < 3:
    sys.exit(1)

  # 获取参数
  input_path = sys.argv[1]
  output_path = sys.argv[2]

  clean_objdump(input_path, output_path)
