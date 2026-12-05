CC = gcc
CFLAGS = -Wall -Wextra
SRCS = main.c interface.c produits.c ventes_fichier.c
TARGET = gestion_stock

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe
