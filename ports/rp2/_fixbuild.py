import os
import shutil
import re


def fix_file_paths(text):
    def _get_replacement(m):
        if m.group(1):  # quoted path
            inner = m.group(1).replace('/', '\\')
            return f'"{inner}"'
        else:            # unquoted path
            return m.group(2).replace('/', '\\')
        #endif
    #enddef

    pattern = r'"([A-Za-z]:[^"]*[\\/][^"]*)"|([A-Za-z]:[\\/][^\s"]+)'
    return re.sub(pattern, _get_replacement, text)
#enddef


def fix_escaped_quotes(text):
    return text.replace("\\\"", "\"\"")
#enddef


FILENAME = os.path.join("CMakeFiles", "qstrdefs.preprocessed.h-0fb6a53.bat")

if os.path.isfile(f"{FILENAME}.sav"):
    print(f"{FILENAME}.sav already exists")
    raise SystemExit
#endif

shutil.copy2(FILENAME, f"{FILENAME}.sav")

with open(f"{FILENAME}.sav") as f:
    text = f.read()
#endwith

text = fix_file_paths(text)
text = fix_escaped_quotes(text)

with open(FILENAME, "wt") as f:
    f.write(text)
#endwith
