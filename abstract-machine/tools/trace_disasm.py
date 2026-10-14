import re
import sys


def pad_objdump(input_file, output_file):
  func_label_pattern = re.compile(r'^[0-9a-fA-F]+\s+<.*>:$')

  try:
    with open(input_file, 'r', encoding='utf-8') as f_in:
      raw_lines = f_in.readlines()
  except FileNotFoundError:
    print(f'错误：找不到原文件 "{input_file}"')
    sys.exit(1)

  cleaned_lines = []
  for line in raw_lines:
    # 1. 先将制表符 \t 展开为固定空格（比如 4 个空格），消除环境渲染差异
    line_expanded = line.expandtabs(4)
    stripped = line_expanded.strip()

    if not stripped:
      continue
    if 'file format' in stripped:
      continue
    if stripped.startswith('Disassembly of section'):
      continue
    if func_label_pattern.match(stripped):
      continue

    # 保存展开并去掉尾部换行后的纯净文本
    cleaned_lines.append(line_expanded.rstrip('\r\n'))

  if not cleaned_lines:
    print('错误：过滤后没有剩余有效指令！')
    sys.exit(1)

  # 2. 计算最大显示长度
  max_len = max(len(line) for line in cleaned_lines)

  # 3. 严格按照 max_len 补齐空格，并统一加上标准的 \n
  padded_lines = []
  for line in cleaned_lines:
    padded_line = line.ljust(max_len) + '\n'
    padded_lines.append(padded_line)

  # 4. 写入新文件
  with open(output_file, 'w', encoding='utf-8') as f_out:
    f_out.writelines(padded_lines)



if __name__ == '__main__':
  if len(sys.argv) < 3:
    print('用法: python pad_objdump.py <原文件> <新文件>')
    sys.exit(1)

  pad_objdump(sys.argv[1], sys.argv[2])
