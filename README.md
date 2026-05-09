# README

# StreamFinder

## Descripción

Este sistema permite explorar y gestionar un extenso catálogo de películas. Los usuarios pueden realizar búsquedas instantáneas por múltiples criterios (género, director, década), aplicar filtros cruzados y administrar una *Watchlist* personalizada. Diseñada para optimizar el descubrimiento de contenido.

## Compilar y ejecutar

1. **Descarga y descomprime** el archivo `.zip` en una carpeta de tu elección.
2. **Abre el proyecto en Visual Studio Code**
    - Inicia Visual Studio Code.
    - Selecciona **Archivo > Abrir carpeta…** y elige la carpeta donde descomprimiste el proyecto.
3. **Compila el código**
    - Abre la terminal integrada (**Terminal > Nueva terminal**).
    - En la terminal, compila el programa con el siguiente comando:
        
        ```bash
        gcc tdas/*.c tarea2.c -Wno-unused-result -o tarea2
        ```
        
        - por si no funciona esta este:
            
            ```bash
            gcc *.c tdas/*.c -o tarea2
            ```
            
4. **Ejecuta el programa**
    - Una vez compilado exitosamente, inicia la aplicación con:
        
        ```bash
        ./tarea2
        ```
        

## Funcionalidades

- **Cargar Catálogo:** Implementado correctamente. Lee el archivo `Top1500.csv` y almacena la información en 4 mapas (tablas hash) distintos, garantizando accesos y búsquedas con complejidad de tiempo constante O(1).
- **Buscar por ID:** Implementado correctamente. Recupera y muestra la información detallada de una película usando su identificador único.
- **Buscar por Género:** Implementado correctamente. Muestra todas las películas que contienen el género especificado.
- **Buscar por Director:** Implementado correctamente. Despliega todas las obras asociadas a un director específico dentro del catálogo.
- **Buscar por Década:** Implementado correctamente. Aplica un cálculo matemático que normaliza automáticamente cualquier año ingresado a su década base (ej. ingresar 1985 busca automáticamente en la lista de 1980).
- **Búsqueda Avanzada (Doble Criterio):** Implementado correctamente. Realiza una búsqueda altamente eficiente filtrando primero el mapa de décadas y luego recorriendo únicamente esa sublista para buscar coincidencias de género.
- **Gestionar Mi Watchlist:** Implementado correctamente mediante un submenú dedicado. Permite:
    - **Agregar:** Solicita un ID, valida que exista en el catálogo general y verifica que no esté duplicado antes de insertarlo en la lista enlazada.
    - **Mostrar:** Despliega todos los títulos almacenados en la lista de seguimiento del usuario.
    - **Eliminar:** Busca un ID dentro de la Watchlist y elimina el nodo correspondiente liberando la memoria correctamente.

## Ejemplo de uso

Paso 1: Cargar el Catálogo

Es el paso obligatorio antes de realizar cualquier búsqueda.

- Al iniciar la aplicación, el sistema muestra el menú principal. Como la memoria está vacía, el primer paso obligatorio es presionar 1

Paso 2: Buscar por ID

Consulta el mapa de IDs para recuperar y mostrar los detalles completos de una película en tiempo constante.

- Selecciona la opcion 2
    - **Usuario ingresa: tt0068646**
    - **Sistema responde:** Imprime en pantalla todos los detalles de la película (Título: The Godfather, Año).

Paso 3: Buscar por Género

Accede al mapa de géneros y recorre la lista enlazada asociada para imprimir todas las películas de esa categoría.

- Selecciona la opcion 3
    - **Usuario ingresa:** Sci-Fi
    - **Sistema responde:** Despliega una lista con todas las películas de ciencia ficción almacenadas en el catálogo.

Paso 4: Buscar por Director

Consulta el mapa de directores y despliega todas las obras asociadas al cineasta ingresado.

- Selecciona la opcion 4
    - **Usuario ingresa:** Christopher Nolan
    - **Sistema responde:** Con todas las obras dirigidas por Christopher Nolan presentes en la base de datos (ej. Inception, Interstellar).

Paso 5: Buscar por Década

Convierte el año ingresado a su década correspondiente mediante un cálculo matemático y despliega la lista de películas de ese periodo.

- Selecciona la opcion 5
    - **Usuario ingresa: 1994** *(El sistema lo redondea automáticamente a 1990)*
    - **Sistema responde:** Muestra todas las películas lanzadas entre 1990 y 1999

Paso 6: Búsqueda Avanzada

Realiza una búsqueda cruzada eficiente recuperando primero la lista de una década y filtrando únicamente esos resultados según el género solicitado.

- Selecciona la opcion 6
    - **Sistema pregunta:** *"Ingrese la década: "* -> Usuario ingresa: 2000
    - **Sistema pregunta:** *"Ingrese el género a buscar: "* -> Usuario ingresa: Drama
    - **Sistema responde:** Filtra y muestra por pantalla únicamente las películas que son del género "Drama" y que fueron estrenadas en la década del 2000.

Paso 7: Menú Watchlist

Controla un submenú, aislando las operaciones de la lista de seguimiento del menú principal.

- Selecciona la opcion 7 y se abre un nuevo menu
    - **Agregar (Opción 1):** El sistema pide un ID. El programa valida que exista en la base general y que no esté repetido, para luego avisar
    - **Eliminar (Opción 2):** El sistema pide el ID a remover. Al ingresarlo, lo saca de la lista enlazada y confirma.
    - **Mostrar (Opción 3):** El sistema despliega una lista numerada con los títulos guardados
    - **Salir (Opción 4):** Cierra el submenú y devuelve al usuario al menú principal.

Paso 8: Salir

- Selecciona la opcion 8
    - Rompe el ciclo principal del menú y finaliza la ejecución de la herramienta de manera segura