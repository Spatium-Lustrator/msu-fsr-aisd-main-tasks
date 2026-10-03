from random import randint
from queue import Queue

operations_count = randint(600, 1000)
capacity = randint(3, 99)

q = Queue(maxsize=capacity)

input_file = open("/home/toma/msu-fsr-aisd-main-tasks/third-term/queue/tests/inputs/7.txt", "w")
output_file = open("/home/toma/msu-fsr-aisd-main-tasks/third-term/queue/tests/outputs/7.txt", "w")

input_file.write(f"{capacity}\n")

def get_day_name(number):

    match number:
        case 0:
            return "Monday"

        case 1:
            return "Tuesday"

        case 2:
            return "Wednesday"

        case 3:
            return "Thursday"

        case 4:
            return "Friday"

        case 5:
            return "Saturday"

        case 6:
            return "Sunday"


        

for i in range(operations_count):

    command = randint(0, 2)
    argument = randint(-2, 10)

    if (command==0):
        input_file.write(f"{command} {argument}\n")
        if q.full() or argument >= 7 or argument < 0:
            output_file.write("-1\n")
        else:
            q.put(argument)

    elif (command==1):
        input_file.write(f"{command}\n")
        if (q.empty()):
            output_file.write("-1\n")
        else:
            output_file.write(get_day_name(q.get()) + "\n")

    else:
        input_file.write(f"{command}\n")
        if(q.empty()):
            output_file.write("-1\n")
        else:
            output_file.write("| " + " ".join([get_day_name(j) for j in q.queue]) + "\n")

print("Done")




