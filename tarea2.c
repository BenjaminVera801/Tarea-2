#include "tdas/extra.h"
#include "tdas/list.h"
#include "tdas/map.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char id[100];
  char title[300];
  char director[300];
  List *genres;
  int year;
  float rating;
} Film;

/* Despliega las opciones del sistema principal */
void mostrarMenuPrincipal() {
  limpiarPantalla();
  puts("========================================");
  puts("     Base de Datos de Películas");
  puts("========================================");

  puts("1) Cargar Películas");
  puts("2) Buscar por id");
  puts("3) Buscar por Genero");
  puts("4) Buscar por Director");
  puts("5) Buscar por Decada");
  puts("6) busqueda avanzada");
  puts("7) Mi Watchlist");
  puts("8) Salir");
}

/* Despliega las opciones específicas para la sub-lista de watchlist */
void mostrarMenuWatchList() {
  limpiarPantalla();
  puts("========================================");
  puts("             Mi Watchlist");
  puts("========================================");
  puts("1) Agregar pelicula");
  puts("2) Eliminar pelicula");
  puts("3) Mostrar Pelicula");
  puts("4) Salir");
}

/* Funciones de comparación para los Mapas */
int is_equal_str(void *key1, void *key2) {
  return strcmp((char *)key1, (char *)key2) == 0;
}
int is_equal_int(void *key1, void *key2) {
  return *(int *)key1 == *(int *)key2; 
}

/* Lee el CSV y distribuye los datos en múltiples mapas */
void cargar_peliculas(Map *pelis_byid, Map *pelis_bygenres, Map *pelis_bydirector, Map *pelis_bydecada) {
  FILE *archivo = fopen("data/Top1500.csv", "r");
  if (archivo == NULL) {
    perror("Error al abrir el archivo"); 
    return;
  }

  char **campos;
  campos = leer_linea_csv(archivo, ','); 
  while ((campos = leer_linea_csv(archivo, ',')) != NULL) {
    Film *peli = (Film *)malloc(sizeof(Film));
    strcpy(peli->id, campos[1]);        
    strcpy(peli->title, campos[5]);     
    peli->genres = split_string(campos[11], ",");       
    peli->year = atoi(campos[10]); 
    peli->rating = atof(campos[8]);
    strcpy(peli->director, campos[14]);

    /* Inserción en mapa de IDs */
    map_insert(pelis_byid, peli->id, peli);

    /* Inserción indexada por géneros */
    char *genre = list_first(peli->genres);
    while (genre != NULL) {
        MapPair *genre_pair = map_search(pelis_bygenres, genre);
        if (genre_pair == NULL) {
            List *new_list = list_create();
            list_pushBack(new_list, peli);
            map_insert(pelis_bygenres, genre, new_list);
        } 
        else {
            List *genre_list = (List *)genre_pair->value;
            list_pushBack(genre_list, peli);
        }
        genre = list_next(peli->genres);
    }

    /* Inserción indexada por director */
    MapPair *dirPair = map_search(pelis_bydirector, peli->director);
    if(dirPair == NULL){
      List *nuevaL = list_create();
      list_pushBack(nuevaL, peli);
      map_insert(pelis_bydirector, peli->director, nuevaL);
    }
    else{
      List *dirList = (List*)dirPair->value;
      list_pushBack(dirList, peli);
    }

    /* Inserción indexada por década con redondeo matemático */
    int decada = (peli->year / 10) * 10;
    MapPair *decPair = map_search(pelis_bydecada, &decada);
    if(decPair == NULL){
      List *nuevaLD = list_create();
      list_pushBack(nuevaLD, peli);
      int *decadaK = (int *)malloc(sizeof(int));
      *decadaK = decada;
      map_insert(pelis_bydecada, decadaK, nuevaLD);
    }
    else{
      List *decL = (List *)decPair->value;
      list_pushBack(decL, peli);
    }
  }
  fclose(archivo); 
  printf("Las Peliculas fueron cargadas exitosamente\n");

  MapPair *pair = map_first(pelis_byid);
  while (pair != NULL) {
    Film *peli = pair->value;
    printf("ID: %s, Título: %s, Año: %d\n", peli->id, peli->title,
           peli->year);

    printf("Géneros: ");
    for(char *genre = list_first(peli->genres); genre != NULL; genre = list_next(peli->genres))
      printf("%s, ", genre);
    printf("\n");
    
    pair = map_next(pelis_byid); 
  }
}

/* Busca una película específica usando su identificador único */
void buscar_por_id(Map *pelis_byid) {
  char id[100]; 
  printf("Ingrese el id de la película: ");
  scanf("%s", id); 
  MapPair *pair = map_search(pelis_byid, id);
  if (pair != NULL) {
    Film *peli =
        pair->value; 
    printf("Título: %s, Año: %d\n", peli->title, peli->year);
  }
  else printf("La película con id %s no existe\n", id);
}

/* Lista de todas las categorías de géneros presentes en el mapa */
void mostrarGenero(Map *pelis_bygenres){
  printf("\n=== Generos Disponibles ===\n");
  MapPair *pair = map_first(pelis_bygenres);
  if(pair == NULL)return;
  while(pair != NULL){
    printf("° %s\n", (char *)pair->key);
    pair = map_next(pelis_bygenres);
  }
  printf("===========================\n");
}

/* Muestra la información detallada de las películas filtradas por género */
void buscarGenero(Map *pelis_bygenres){
  char genero[100];
  mostrarGenero(pelis_bygenres);
  printf("\nIngresa el genero de la pelicula deseada: ");
  scanf(" %99[^\n]", genero);

  MapPair *pair = map_search(pelis_bygenres, genero);
  if(pair == NULL){
    printf("No se encontro la pelicula para el genero %s. ", genero);
    printf("Revisa que este bien escrito o si cargaste las peliculas.\n");
    return;
  }

  List *listaP = (List *)pair->value;
  printf("\n====== Peliculas del Genero: %s ======\n", genero);

  Film *peli = (Film *)list_first(listaP);
  while(peli != NULL){
    printf("----------------------------------------\n");
    printf("ID       : %s\n", peli->id);
    printf("Título   : %s\n", peli->title);
    printf("Director : %s\n", peli->director);
    printf("Año      : %d\n", peli->year);
    printf("Rating   : %.1f\n", peli->rating);
    printf("Géneros  : ");
    char *generoA = (char *)list_first(peli->genres);
    while (generoA != NULL) {
        printf("%s", generoA); 
        generoA = (char *)list_next(peli->genres);
        if (generoA != NULL) {
            printf(" - ");
        }
    }
    printf("\n"); 
    peli = (Film *)list_next(listaP);
  }
  printf("========================================\n");
}

/* Filtra los títulos (peliculas) basándose en el nombre del director */
void buscarDirector(Map *pelis_bydirector){
  char director[100];
  printf("Ingresa el nombre del director (ej: Billy Wilder): ");
  scanf(" %99[^\n]", director);
  
  MapPair *pair = map_search(pelis_bydirector, director);
  if(pair == NULL){
    printf("No se encontraron peliculas del director %s \n", director);
    return;
  }
  List *listP = (List *)pair->value;
  printf("\n====== Peliculas dirigidas por %s ======\n", director);
  Film *peli = (Film *)list_first(listP);
  while(peli != NULL){
    printf("° Titulo: %s, Año: %d\n", peli->title, peli->year);
    peli = (Film *)list_next(listP);
  }
  printf("========================================\n");
}

/* Muestra películas de un periodo de 10 años, redondeando el año ingresado */
void buscarDecada(Map *pelis_bydecada){
  int decada;
  printf("Ingresa la decada que desea buscar (ej 1990): ");
  scanf("%d", &decada);
  decada = (decada / 10) * 10;
  MapPair *pair = map_search(pelis_bydecada, &decada);
  if(pair == NULL){
    printf("No se encontraron peliculas de la decada %d \n", decada);
    return;
  }

  List *listP = (List *)pair->value;
  printf("\n====== Peliculas de la decada %d ======\n", decada);
  Film *peli = (Film *)list_first(listP);
  while(peli != NULL){
    printf("----------------------------------------\n");
    printf("Título   : %s\n", peli->title);
    printf("Año      : %d\n", peli->year);
    printf("Rating   : %.1f\n", peli->rating);
    peli = (Film *)list_next(listP);
  }
  printf("=======================================\n");
}

/* Filtra por década y busca coincidencias de género */
void busquedaAvanzada(Map *pelis_bydecada, Map *pelis_bygenres){
  int decada; 
  char genero[100];
  int encontrados = 0;
  printf("Ingresa la Decada (ej 1990): ");
  scanf("%d", &decada);
  decada = (decada / 10) * 10;
  printf("Ingresa el Genero: ");
  scanf(" %99[^\n]", genero);
  
  if(map_search(pelis_bygenres, genero) == NULL){
    printf("\nEl genero %s no existe o esta mal escrito\n", genero);
    return;
  }
  MapPair *pair = map_search(pelis_bydecada, &decada);
  if(pair == NULL){
    printf("\nNo hay ninguna pelicula registrada en esa decada de %d\n", decada);
    return;
  }
  List *listaDec = (List *)pair->value;
  Film *peli = (Film *)list_first(listaDec);
  
  while(peli != NULL){
    char *generoA = list_first(peli->genres);
    int tieneG = 0;
    while(generoA != NULL){
      if(strstr(generoA, genero) != NULL){
        tieneG = 1;
        break;
      }
      generoA = list_next(peli->genres);
    }
    if(tieneG == 1){
      printf("° Titulo: %s, Año: %d, Rating: %.1f\n", peli->title, peli->year, peli->rating);
      encontrados++;
    }
    peli = (Film *)list_next(listaDec);
  }
  if(encontrados == 0) printf("No se encontraron peliculas de %s en la decada de %d\n", genero, decada);
  else printf("Se encontraron %d peliculas\n", encontrados);
}

/* Agrega una película a la lista personalizada validando existencia y duplicados */
void agregarWatchList(Map *pelis_byid, List *watchlist){
  char id[100];
  printf("Ingresa el id de la pelicula que desea agregar: ");
  scanf(" %99[^\n]", id);
  MapPair *pair = map_search(pelis_byid, id);
  if(pair == NULL){
    printf("La película con id '%s' no existe\n", id);
    return;
  }
  
  Film *peli = (Film *)pair->value;
  Film *aux = (Film *) list_first(watchlist);

  while(aux != NULL){
    if(strcmp(aux->id, peli->id) == 0){
      printf("La película '%s' ya está en tu Watchlist\n", peli->title);
      return;
    }
    aux = (Film * )list_next(watchlist);
  }

  list_pushBack(watchlist, peli);
  printf("Se agrego la pelicula %s con exito\n", peli->title);
}

/* Recorre secuencialmente la lista enlazada de seguimiento */
void mostrarWatchList(List *watchlist){
  printf("\n=== Mi Watchlist ===\n");
  Film *peli = (Film *)list_first(watchlist);
  if(peli == NULL){
    printf("Tu watchlist esta vacia, agrega algo primero :)\n");
    printf("====================\n");
    return;
  }

  int contador = 1;
  while(peli != NULL){
    printf("%d) %s (%d) - Rating: %.1f\n", contador, peli->title, peli->year, peli->rating);
    peli = (Film *)list_next(watchlist);
    contador++;
  }
  printf("====================\n");
}

/* Busca un ID en la Watchlist y elimina el nodo actual */
void eliminarWatchList(List *watchlist){
  char id[100];
  if(list_first(watchlist) == NULL){
    printf("tu watchlist esta vacia\n");
    return;
  }
  mostrarWatchList(watchlist);
  printf("Ingrese el id de la película que desea eliminar: ");
  scanf(" %99[^\n]", id);

  Film *peli = (Film *)list_first(watchlist);
  while(peli != NULL){
    if(strcmp(peli->id, id) == 0){
      list_popCurrent(watchlist);
      printf("La pelicula '%s' ha sido eliminada de tu watchlist\n", peli->title);
      return;
    }
    peli = (Film *)list_next(watchlist);
  }
}
void limpiar_memoria(Map *pelis_byid, Map *pelis_bygenres, Map *pelis_bydirector, Map *pelis_bydecada, List *watchlist) {
    MapPair *pair = map_first(pelis_byid);
    while (pair != NULL) {
        Film *peli = (Film *)pair->value;
        list_clean(peli->genres); 
        free(peli->genres);
        free(peli);
        pair = map_next(pelis_byid);
    }
  
    MapPair *gPair = map_first(pelis_bygenres);
    while (gPair != NULL) {
        List *l = (List *)gPair->value;
        list_clean(l); free(l);
        gPair = map_next(pelis_bygenres);
    }

    MapPair *dPair = map_first(pelis_bydirector);
    while (dPair != NULL) {
        List *l = (List *)dPair->value;
        list_clean(l); free(l);
        dPair = map_next(pelis_bydirector);
    }

    MapPair *decPair = map_first(pelis_bydecada);
    while (decPair != NULL) {
        List *l = (List *)decPair->value;
        list_clean(l); free(l);
        free((int *)decPair->key); 
        decPair = map_next(pelis_bydecada);
    }

    list_clean(watchlist);
    free(watchlist);

    map_clean(pelis_byid); free(pelis_byid);
    map_clean(pelis_bygenres); free(pelis_bygenres);
    map_clean(pelis_bydirector); free(pelis_bydirector);
    map_clean(pelis_bydecada); free(pelis_bydecada);
}

/* Controla el flujo del submenú de la Watchlist */
void watchList(Map *pelis_byid, List *watchlist){
  char opcion; 
  do{
    mostrarMenuWatchList();
      printf("Ingrese su opción: ");
      scanf(" %c", &opcion);
    switch(opcion){
      case '1':
        agregarWatchList(pelis_byid, watchlist);
        break;
      case '2':
        eliminarWatchList(watchlist);
        break;
      case '3':
        mostrarWatchList(watchlist);
        break;
      case '4':
        printf("Volviendo al menú principal...\n");
        break;
    }
    if (opcion != '4'){
      presioneTeclaParaContinuar();
    }
  } while (opcion != '4');
  return;
}

/* Menu Principal, inicializa estructuras y ciclo */
int main() {
  char opcion;
  Map *pelis_byid = map_create(is_equal_str);
  Map *pelis_bygenres = map_create(is_equal_str);
  Map *pelis_bydirector = map_create(is_equal_str);
  Map *pelis_bydecada = map_create(is_equal_int);
  List *watchlist = list_create();
  do {
    mostrarMenuPrincipal();
    printf("Ingrese su opción: ");
    scanf(" %c", &opcion);

    switch (opcion) {
    case '1':
      cargar_peliculas(pelis_byid, pelis_bygenres, pelis_bydirector, pelis_bydecada);
      break;
    case '2':
      buscar_por_id(pelis_byid);
      break;
    case '3':
      buscarGenero(pelis_bygenres);
      break;
    case '4':
      buscarDirector(pelis_bydirector);
      break;
    case '5':
      buscarDecada(pelis_bydecada);
      break;
    case '6':
      busquedaAvanzada(pelis_bydecada, pelis_bygenres);
      break;
    case '7':
      watchList(pelis_byid, watchlist);
      
      break;
    }
    presioneTeclaParaContinuar();

  } while (opcion != '8');
  limpiar_memoria(pelis_byid, pelis_bygenres, pelis_bydirector, pelis_bydecada, watchlist);
  return 0;
}