#!/usr/bin/env python3
# -*- coding: utf-8 -*-
import os
import sys

sys.stdout.reconfigure(encoding='utf-8')

base_dir = r"C:\Users\BOX\Desktop\data\挂载节点"
categories = {}

for root, dirs, files in os.walk(base_dir):
    for filename in files:
        if not filename.endswith('.txt'):
            continue

        filepath = os.path.join(root, filename)
        rel_path = os.path.relpath(filepath, base_dir)
        category = os.path.dirname(rel_path)

        if category not in categories:
            categories[category] = []

        with open(filepath, 'r', encoding='utf-8') as f:
            for line_num, line in enumerate(f, 1):
                line = line.strip()
                if not line:
                    continue
                parts = line.split('\t')
                if len(parts) >= 2:
                    hash_val = parts[0].strip()
                    name = parts[1].strip()
                    if hash_val.isdigit():
                        categories[category].append((hash_val, name))

# 输出C++代码
print("static std::vector<std::pair<std::string, std::vector<HashEntry>>> 挂载节点分类 = {")

for category in sorted(categories.keys()):
    entries = categories[category]
    cat_name = category.replace('\\', '/')
    print(f'    {{"{cat_name}", {{')
    for hash_val, name in entries:
        print(f'        {{{hash_val}ULL, "{name}", ""}},')
    print('    }},')

print("};")
