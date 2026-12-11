[Eli Thullen's Color Vision Project: v03]
This is my final deliverable for CSCI-111. This program takes an unlimited number of color values of either the hexadecimal or rgb convention from either a file or the console and compares them to each other to assess for closeness and potential issues with human distinguishability.
It does this not only for the eyesight of the average person, but also assesses for the seven most common kinds of color blindness: Protanomaly, Protanopia, Deuteranomaly, Deuteranopia, Tritanomaly, Tritanopia, and Monochromacy.
The algorithm that I used to simulate these kinds of color blindnesses can be found on table one of the following page: https://www.inf.ufrgs.br/~oliveira/pubs_files/CVD_Simulation/CVD_Simulation.html.
This website contains supplemental resources to a 2009 study by Gustavo M. Machado, Manuel M. Oliveira, and Leandro A. F. Fernandes called "A Physiologically-based Model for Simulation of Color Vision Deficiency".
This chart contains data specific to 10 different levels of each kind of color blindness. I used the most extreme level, level 1.0, to simulate Protanopia, Deuteranopia, and Tritanopia, which represent the most extreme forms of color blindness. Individuals suffering from them completely lack the cones to perceive the various colors they represent.
For the forms of color blindness that represent only partial loss of individual color perception, I used level 0.6 at the suggestion of Claude.
For Monochromacy, I used a very simple algorithm that consisted of simply taking the average of each value and re-assigning that average back to each value. 
Though this program is still far from optimal, I think it represents an enourmous amount of progress in my C++ knowldege and programmatic thinking in general. Thank you.
----------------------------------------------------------------
Version 3.0 Changes:
- compleately reworked the color blindness algoirithm to reflect the findings of this paper: https://www.inf.ufrgs.br/~oliveira/pubs_files/CVD_Simulation/CVD_Simulation.html 
- streamlined the flow of data by using the "Color" class and "subColor" structs instead of a mess of nested vectors
- made the function "padrgb()" be pass-by-reference to make it more efficient and fullfill a missing second deliverable requirement.
- completely reworked the output logic to make it far more user-friendly and readable
- added support for Protanomaly and Protanopia 
- reworked the distance calculation to use a more sophisticated 3d distance formula
- and more, (I re-wrote most of the project from the second deliverable)
-----------------------------------------------------------------
Version 2.0 Changes:
- added hexadcimal input functionality
- added the ability to read colors from a file
- added 5 kinds of color blindness filters
- added the ability to compare an unlimited amount of numbers
- added granularity to color closeness feedback
-----------------------------------------------------------------
How to use Config: ]---------------------------------------------

in config.yaml, you will see the following two properties:

  input_format: hexadecimal
  // input_format is the color convention that the user would like to input their colors as, it can be "hexadecimal" or "rgb"

  input_type: console
  // input_type is the mode with which the user would like to provide the program with the colors, it can be "console" or "file"
-----------------------------------------------------------------
How to format input files: ]-------------------------------------

For Hexidecimal:
  Hexidecimal values starting with '#'s and seperated by spaces or newlines.
  ex: #60B280 #0A766C #08BFFB #3A4844 #A14A50...

For RGB:
  RGB values with no spaces or extra characters between them, seperated by spaces or newlines.
  ex: 123123123 009253125 213089099...

The relative filepath will be requested in the program, so it is advised to put the files of values in the parent folder of this project.
-----------------------------------------------------------------