
# Makefile du projet CrashTech

all: crashTech

crashTech: main.o affichage.o csv.o year_data.o age_data.o crash_data.o avl.o victime.o vehicule.o age.o
	gcc main.o affichage.o csv.o year_data.o age_data.o crash_data.o avl.o victime.o vehicule.o age.o -o crashTech

main.o: main.c
	gcc -c main.c

affichage.o: affichage.c
	gcc -c affichage.c

csv.o: csv.c
	gcc -c csv.c

year_data.o: year_data.c
	gcc -c year_data.c

age_data.o: age_data.c
	gcc -c age_data.c

crash_data.o: crash_data.c
	gcc -c crash_data.c

avl.o: avl.c
	gcc -c avl.c

victime.o: victime.c
	gcc -c victime.c

vehicule.o: vehicule.c
	gcc -c vehicule.c

age.o: age.c
	gcc -c age.c

clean:
	rm -f *.o crashTech

.PHONY: all clean
