melody = ""

# Axel F
melody += "4g2 8.#a2 16g2 16- 16g2 8c3 8g2 8f2 4g2 8.d3 16g2 16- 16g2 8#d3 8d3 8#a2 8g2 8d3 8g3 16g2 16f2 16- 16f2 8d2 8a2 2g2 "

# Star wars
#melody += "4a1 4a1 4a1 4f1 16c2 4a1 4f1 16c2 2a1 4e2 4e2 4e2 4f2 16c2 4#g1 4f1 16c2 2a1 4a2 4a1 16a1 4a2 4#g2 16g2 16#f2 16f2 4#f2 8#a1 4#d2 4d2 16#c2 16c2 16b1 4c2 8f1 4#g1 4f1 16#g1 4c2 4a1 16c2 2e2 "

# Harry Potter
#melody += "8b1 8.e2 16g2 8#f2 4e2 8b2 4.a2 4.#f2 8.e2 16g2 8#f2 4d2 8f2 2b1 8- 8b1 8.e2 16g2 8#f2 4e2 8b2 4d3 8#c3 4c3 8#g2 8.c3 16b2 8#a2 4#f2 8g2 2e2 8- 8g2 4b2 8g2 4b2 8g2 4c3 8b2 4#a2 8#f2 8.g2 16b2 8#a2 4#a1 "

# Pink Panther
#melody += "8#g1 2a1 8b1 2c2 8#g1 8a1 8b1 8c2 8f2 8e2 8a1 8c2 8e2 2#d2 16d2 16c2 16a1 8g1 1a1 8#g1 2a1 8b1 2c2 8#g1 8a1 8b1 8c2 8f2 8e2 8c2 8e2 8a2 1#g2 8#g1 2a1 8b1 2c2 16#g1 8a1 8b1 8c2 8f2 8e2 8a1 8c2 8e2 2#d2 8d2 16c2 16a1 "

# Star Wars 2
#melody += "8#c1 8#c1 16#c1 2#f1 2#c2 8b1 16#a1 8#g1 2#f2 4#c2 8b1 16#a1 8#g1 2#f2 4#c2 8b1 16#a1 8b1 2#g1 8#c1 8#c1 16#c1 2#f1 2#c2 8b1 16#a1 8#g1 2#f2 4#c2 8b1 16#a1 8#g1 2#f2 4#c2 8b1 16#a1 8b1 2#g1 4#c1 16#c1 2#d1 8#c2 8b1 8#a1 8#g1 8#f1 16#f1 8#g1 16#a1 4#g1 "

# Final countdown
#melody += "4- 8- 16b2 16a2 4b2 4e2 4- 8- 16c3 16b2 8c3 8b2 4a2 4- 8- 16c3 16b2 4c3 4e2 4- 8- 16a2 16g2 8a2 8g2 8#f2 8a2 4g2 8- 16#f2 16g2 4a2 8- 16g2 16a2 8b2 8a2 8g2 8#f2 4e2 4c3 2b2 4- 16b2 16c3 16b2 16a2 1b2 "

# Phanthom of the Opera
#melody += "4e1 4a1 4e1 4g1 8f1 2f1 4d1 4g1 8d1 1e1 4e1 4a1 4e1 4g1 8f1 2f1 4d1 4g1 8d1 1e1 4e1 4a1 4c2 4e2 8d2 2d2 4d2 4g2 8d2 1e2 4e2 1a2 8g2 8f2 8e2 8d2 8c2 8b1 8a1 1#g1 4f1 4f1 8e1 1e1 "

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

