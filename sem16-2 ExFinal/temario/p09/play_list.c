#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Cancion {
    char titulo[50];
    char artista[50];
    struct Cancion *siguiente;
} Cancion;

// Insertar al inicio
Cancion* agregarCancion(Cancion *playlist, char *titulo, char *artista) {
    Cancion *nueva = (Cancion*)malloc(sizeof(Cancion));
    strcpy(nueva->titulo, titulo);
    strcpy(nueva->artista, artista);
    nueva->siguiente = playlist;
    return nueva;
}

// Eliminar una canción específica
Cancion* eliminarCancion(Cancion *playlist, char *titulo) {
    Cancion *actual = playlist;
    Cancion *anterior = NULL;
    
    while (actual != NULL && strcmp(actual->titulo, titulo) != 0) {
        anterior = actual;
        actual = actual->siguiente;
    }
    
    if (actual == NULL) {
        printf("Cancion '%s' no encontrada.\n", titulo);
        return playlist;
    }
    
    if (anterior == NULL) {
        playlist = actual->siguiente;
    } else {
        anterior->siguiente = actual->siguiente;
    }
    free(actual);
    printf("Cancion '%s' eliminada.\n", titulo);
    return playlist;
}

void mostrarPlaylist(Cancion *playlist) {
    printf("--- Playlist Actual ---\n");
    while (playlist != NULL) {
        printf("%-30s - %s\n", playlist->titulo, playlist->artista);
        playlist = playlist->siguiente;
    }
}

void liberarPlaylist(Cancion *playlist) {
    while (playlist != NULL) {
        Cancion *temp = playlist;
        playlist = playlist->siguiente;
        free(temp);
    }
}

int main() {
    Cancion *miPlaylist = NULL;
    
    miPlaylist = agregarCancion(miPlaylist, "Bohemian Rhapsody", "Queen");
    miPlaylist = agregarCancion(miPlaylist, "Imagine", "John Lennon");
    miPlaylist = agregarCancion(miPlaylist, "Billie Jean", "Michael Jackson");
    
    mostrarPlaylist(miPlaylist);
    
    // Eliminar una canción
    miPlaylist = eliminarCancion(miPlaylist, "Imagine");
    
    printf("\nDespues de eliminar:\n");
    mostrarPlaylist(miPlaylist);
    
    liberarPlaylist(miPlaylist);
    return 0;
}