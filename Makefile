CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -g
CPPFLAGS ?= -Iinclude
LDLIBS ?= -pthread

.PHONY: all clean test
all:
	@echo "Squelette du projet : les cibles seront activées après validation de l'environnement et des interfaces."

test:
	@echo "Ajoutez ici les commandes de tests de chaque module."

clean:
	rm -rf build
