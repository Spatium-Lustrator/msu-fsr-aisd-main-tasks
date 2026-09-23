from random import randint
from queue import Queue

operations_count = randint(600, 1000)
capacity = randint(3, 99)

q = Queue(maxsize=capacity)

input_file = open("/home/toma/msu-fsr-aisd-main-tasks/third-term/queue/tests/inputs/5.txt", "w")
output_file = open("/home/toma/msu-fsr-aisd-main-tasks/third-term/queue/tests/outputs/5.txt", "w")

input_file.write(f"{capacity}\n")

for i in range(operations_count):

    command = randint(0, 2)
    argument = randint(-1000, 1000)

    if (command==0):
        input_file.write(f"{command} {argument}\n")
        if q.full():
            output_file.write("-1\n")
        else:
            q.put(argument)

    elif (command==1):
        input_file.write(f"{command}\n")
        if (q.empty()):
            output_file.write("-1\n")
        else:
            output_file.write(str(q.get()) + "\n")

    else:
        input_file.write(f"{command}\n")
        if(q.empty()):
            output_file.write("-1\n")
        else:
            output_file.write("| " + " ".join(map(str, q.queue)) + "\n")

print("Done")




