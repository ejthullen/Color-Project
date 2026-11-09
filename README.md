This is a very simple color comparison program that takes two sets of RGB values and determines whether all three values of a given color are within 50 of the corresponding values of the other color.
Version 2.0: What's New:
- added hexadcimal input functionality
- added the ability to read colors from a file
- added 5 kinds of color blindness filters
- added the ability to compare an unlimited amount of numbers
- added granularity to color closeness feedback

How to use Config:

in config.yaml, you will see the following two properties:

input_format: hexadecimal
// input_format is the color convention that the user would like to input their colors as, it can be "hexadecimal" or "rgb"

input_type: console
// input_type is the mode with which the user would like to provide the program with the colors, it can be "console" or "file"