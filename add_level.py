import sys

if(len(sys.argv)<=1):
    print("--usage : python3 add_level.py [<FILENAME>]")
    exit()
filename = sys.argv[1]
codename = filename.replace(".tmx","")
with open("assets/oconv.txt", "a") as conf:
    conf.write("\nLevels/"+filename+" : tiled_level,"+codename)

f = open("src/menu.c","r")
content = f.read()
if(codename in content):
    print("error : level already exists")
    exit()
f.close()
f = open("src/menu.c","w").close()
with open("src/menu.c","r+") as menu:
    namenamed = codename+"_named"
    string = "map_named_t " + namenamed + ";\n\t"
    string += "char *name_" + namenamed + " = \""+ input("Nom du niveau ? ") + "\";\n\t"
    string += namenamed + ".difficulty = " + input("Difficulté /5 du niveau ? ") + ";\n\t"
    string += namenamed + ".name = name_" + namenamed + ";\n\t"
    string += namenamed + ".map = &" +codename+";\n\t"
    string += "maps[numberofmaps] = &" + namenamed + ";\n\t"
    string += "numberofmaps+=1;\n\t"

    menu.write(content.replace("//here come codes","extern map_t "+codename+";\n//here come codes").replace("//here add level",string + "//here add level\n").replace("\00",""))