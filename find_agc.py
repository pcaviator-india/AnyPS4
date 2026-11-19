with open(r'c:\PersonalProjects\AnyPs4\AnyPS4\core\libs\CMakeLists.txt', 'r') as f:
    content = f.read()

lines = content.split('\n')
for i, line in enumerate(lines):
    if 'AgcDriver' in line:
        print(f'{i+1}: {line}')