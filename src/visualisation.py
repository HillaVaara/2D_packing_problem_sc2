import matplotlib.pyplot as plt
import numpy as np
import sys

def main():
    filename = sys.argv[1]
    file = open(filename, "r")
    content = file.read()
    file.close()
    if "initial" in filename or "final" in filename: #Plots a configuration of rectangles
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
        if "initial" in filename:
            plt.title("Initial configuration")
        else:
            plt.title("Final configuration")
        if len(sys.argv[0:]) >= 3:
            plt.xlim(0, float(sys.argv[2]))
            plt.ylim(0, float(sys.argv[2]))
        plt.show()

    elif "footprint" in filename: #Plots the footprint as a function of simulation step
        elems_list_str = content.split("\n")
        elems_list_str.pop(-1)
        listoflists_str = [line.split(" ") for line in elems_list_str]
        steps = [float(elem[0]) for elem in listoflists_str]
        footprints = [float(elem[1]) for elem in listoflists_str]
        plt.plot(steps, footprints, linewidth="0.5")
        plt.title("Footprint as a function of simulation step")
        plt.xlabel("Simulation step")
        plt.ylabel("Value of the footprint function")
        plt.show()

main()