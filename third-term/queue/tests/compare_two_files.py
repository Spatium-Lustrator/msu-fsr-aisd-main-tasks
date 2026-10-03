import difflib
import sys

with open("/home/toma/msu-fsr-aisd-main-tasks/third-term/queue/tests/outputs/7.txt", 'r') as sample, open("/home/toma/msu-fsr-aisd-main-tasks/third-term/queue/tests/outputs-program/7.txt", 'r') as out:

    lines1 = sample.readlines()
    lines2 = out.readlines()

    diff = list(difflib.unified_diff(lines1, lines2, fromfile="/home/toma/msu-fsr-aisd-main-tasks/third-term/queue/tests/outputs/7.txt", tofile="/home/toma/msu-fsr-aisd-main-tasks/third-term/queue/tests/outputs-program/7.txt"))

    if not diff:
        print("Yep, all good")

    else:
        print(diff)
        sys.stdout.writelines(diff)