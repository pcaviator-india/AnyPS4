import os

# Read the current main file
with open(r'c:\PersonalProjects\AnyPs4\AnyPS4\core\relinker\elfpatcher\src\windows\WindowsPePatcher.cpp', 'r') as f:
    main_content = f.read()

# Read the PLT functions from the separate file
with open(r'c:\PersonalProjects\AnyPs4\AnyPS4\core\relinker\elfpatcher\src\windows\WindowsPePatcher.plt.cpp', 'r') as f:
    plt_content = f.read()

# Remove the namespace wrapper from plt_content
plt_content = plt_content.replace('namespace Elfpatcher::Windows {\n\n', '').replace('\n}\n', '\n')

# Find the location to insert PLT functions (after writeGotStub function)
insert_marker = 'void writeGotStub(std::vector<PeSection>& sections, const std::uint32_t targetRva, const std::uint32_t stubRva, const std::uint64_t imageBase) {'
idx = main_content.find(insert_marker)
if idx >= 0:
    # Find the end of writeGotStub function
    brace_count = 0
    i = idx
    in_function = False
    while i < len(main_content):
        if main_content[i] == '{':
            brace_count += 1
            in_function = True
        elif main_content[i] == '}':
            brace_count -= 1
            if in_function and brace_count == 0:
                insert_pos = i + 1
                break
        i += 1
    else:
        insert_pos = len(main_content)
    
    # Insert PLT functions after writeGotStub
    new_content = main_content[:insert_pos] + '\n\n' + plt_content + '\n\n' + main_content[insert_pos:]
    
    # Also remove the include line
    new_content = new_content.replace('#include "WindowsPePatcher.plt.cpp"\n', '')
    
    with open(r'c:\PersonalProjects\AnyPs4\AnyPS4\core\relinker\elfpatcher\src\windows\WindowsPePatcher.cpp', 'w') as f:
        f.write(new_content)
    print('Merged PLT functions into main file')