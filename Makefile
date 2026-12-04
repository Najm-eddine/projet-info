CC = gcc
CFLAGS = -Wall -Wextra -std=c11

crashTech: main.c main.h annees.c annees.h ages.c ages.h accidents.c accidents.h
	$(CC) $(CFLAGS) main.c annees.c ages.c accidents.c -o crashTech

.PHONY: run clean

run: crashTech
	./crashTech $(ARGS)

clean:
	rm -f crashTech
