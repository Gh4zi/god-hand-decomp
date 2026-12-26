"""tools/dk.sh python3 process/tools/test_draft.py: finished functions of a small file, drafted again, must match."""
import re
import subprocess
import sys

out = subprocess.run([sys.executable, 'process/tools/draft.py', '--unit', 'cOm05', '--test'], stdout=subprocess.PIPE, text=True).stdout
n = int(re.search(r'(\d+) match', out).group(1))
print('ok' if n >= 3 else 'FAIL\n' + out)
sys.exit(n < 3)
