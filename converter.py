import os

input_dir  = "source"
output_dir = "../_config/"
melody = ""

duration_dict = {
    "64.": 48,
    "64":  32,
    "32.": 96,
    "32":  64,
    "16.": 187,
    "16":  125,
    "8.":  375,
    "8":   250,
    "4.":  750,
    "4":   500,
    "2.":  1500,
    "2":   1000,
    "1.":  3000,
    "1":   2000,
}

frequency_dict = {
    "#c1": 277,
    "c1":  262,
    "#d1": 311,
    "d1":  294,
    "e1":  330,
    "#f1": 370,
    "f1":  349,
    "#g1": 415,
    "g1":  392,
    "#a1": 466,
    "a1":  440,
    "b1":  494,
    "#c2": 554,
    "c2":  523,
    "#d2": 622,
    "d2":  587,
    "e2":  659,
    "#f2": 740,
    "f2":  698,
    "#g2": 831,
    "g2":  784,
    "#a2": 932,
    "a2":  880,
    "b2":  988,
    "#c3": 1109,
    "c3":  1047,
    "#d3": 1245,
    "d3":  1175,
    "e3":  1319,
    "#f3": 1480,
    "f3":  1397,
    "#g3": 1661,
    "g3":  1568,
    "#a3": 1865,
    "a3":  1760,
    "b3":  1976,
    "-":   0,
}

def convert(source_file, cpp_file, h_file):
    print(f"Processing: {source_file}")
    print(f"cpp_file:   {cpp_file}")
    print(f"h_file:     {h_file}")

    with open(f"{input_dir}/{source_file}", "r", encoding="utf-8") as source:
        data = source.read()
        notes = data.split(" ")
        print(notes)


if __name__ == "__main__":
    if not os.path.exists(output_dir):
        os.makedirs(output_dir)

    with open(f"{output_dir}/result.cpp", "w", encoding="utf-8") as cpp_file:
        cpp_file.write('#include "player_melodies.h"\n')
        cpp_file.write("\n")
        cpp_file.write("namespace player {\n")
        cpp_file.write("\n")
        cpp_file.write("    // First number  - note duration in ms\n")
        cpp_file.write("    // Second number - note frequency in Hz\n")
        cpp_file.write("    \n")

        with open(f"{output_dir}/result.h", "w", encoding="utf-8") as h_file:
            h_file.write("#ifndef PLAYER_MELODIES_H_\n")
            h_file.write("#define PLAYER_MELODIES_H_\n")
            h_file.write("\n")
            h_file.write("#include <inttypes.h>\n")
            h_file.write("\n")
            h_file.write("namespace player {\n")
            
    
            source_files = os.listdir(input_dir)
            
            for source_file in source_files:
                if ".txt" in source_file:
                    convert(source_file, cpp_file, h_file)

            h_file.write("}\n")
            h_file.write("\n")
            h_file.write("#endif /* PLAYER_MELODIES_H_ */\n")
            h_file.write("\n")

        cpp_file.write("}\n")
        cpp_file.write("\n")

"""
melody = melody.strip()
notes = melody.split(" ")

print("const uint16_t melody_[] = {")

# Parse note and find its frequency and half period values
for note in notes:
    
    freq = None
    dura = None
    
    for frequency in frequency_dict:
        if frequency in note:
            note_without_frequency = note.replace(frequency, "")
            freq = frequency_dict[frequency]
            break
    
    for duration in duration_dict:
        if duration in note_without_frequency:
            dura = duration_dict[duration]
            break
            
    print(f"\t{dura},\t{freq},\t// {note}")

print("\t0,\t0,\t// end")
print("};")

"""
