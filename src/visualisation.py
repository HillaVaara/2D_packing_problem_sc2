import matplotlib.pyplot as plt
import numpy as np
import sys

def main():
    filename = sys.argv[1]
    file = open(filename, "r")
    content = file.read()
    file.close()

    elems_list_str = content.split("\n")
    elems_list_str.pop(0)
    elems_list_str.pop(-1)
    listoflists_str = [line.split(" ") for line in elems_list_str]

    x_coordinates = [float(elem[0]) for elem in listoflists_str]
    y_coordinates = [float(elem[1]) for elem in listoflists_str]
    widths = [float(elem[2]) for elem in listoflists_str]
    heights = [float(elem[3]) for elem in listoflists_str]

    for k in range(0, len(x_coordinates)):
        plt.hlines(y = y_coordinates[k], xmin= x_coordinates[k], xmax= x_coordinates[k] + widths[k], color = 'red')
        plt.hlines(y = y_coordinates[k] + heights[k], xmin= x_coordinates[k], xmax= x_coordinates[k] + widths[k], color = 'red')
        plt.vlines(x = x_coordinates[k], ymin= y_coordinates[k], ymax= y_coordinates[k] + heights[k], color = 'red')
        plt.vlines(x = x_coordinates[k] + widths[k], ymin= y_coordinates[k], ymax= y_coordinates[k] + heights[k], color = 'red')
    plt.show()
    # plt.legend()

main()