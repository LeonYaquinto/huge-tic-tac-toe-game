El juego funciona con un sistema de coordenadas donde los subtableros y casillas se identifican en un rango de [0 ; 2].
El programa necesita ser corrido junto a dos archivos, uno que contenga los nombres en dos líneas y otro que puede tener cualquier cosa.
Nuestra solución al problema propone generar subtableros en forma de estructuras, entonces, el tablero grande, el general, sera una estructura donde sus tableros seran de tipo estructura de subtablero. De esta forma tanto los subtableros y el tablero general, acarrean consigo, un ganador cada uno. 

Compilación: gcc main.c -o "nombre"
Ejecución: ./"nombre" nombres.txt resultado.txt

Finalidad de cada función:

separar_nombres: Toma un archivo con los nombres de los participantes, y los separa para poder usarlos a lo largo del juego. A su vez, se relaciona el primer nombre con la 'X' y el segundo nombre con la 'O'.

guardar_resultado: Esta función guarda el tablero final y el ganador de la partida en un archivo.

inicio_subtablero: Esta función hace que las estructuras subtableros tengan tanto el tablero como el ganador de dicho tablero en blanco.

inicio_tablero: Esta función llama a la función previamente mencionada e inicia el tablero general poniendo todos sus subtableros en blanco y sus ganadores también.

imprr: Imprime una fila de un subtablero.

imprimir_filas: Imprime un subtablero completo.

imprimir_subtablero (no usada): Esta función se encarga de imprimer un tablero de forma individual con el típico formato de los tableros del tateti.

imprimir_tablero_grande (no usada): Esta función llama a la función anterior e imprime los tableros uno abajo del otro dando además sus coordenadas.

verificar_subtablero: Esta función se encarga de verificar si en los subtableros individuales si se puede seguir jugando o si ya se produjo una victoria o empate, devolviendo lo que haya pasado.

verificar_tablero: Esta función verifica en base a los ganadores de cada subtablero, si se puede seguir jugando o si la partida finalizo tanto en victoria como en empate, devolviendo lo que haya pasado.

subtablero_lleno: Esta función verifica si un subtablero ya se ha llenado, lo que nos sirve para saber si este tablero se puede seguir usando.

realizar_jugada: Esta función contiene la lógica de las jugadas, ya que se le pasa el tablero en el que se debe jugar, el jugador que ocupa el turno actual, y las coordenadas de la casilla donde se debe jugar y devuelve un mensaje de error si el movimiento no se puede hacer o en caso contrario, realiza la jugada

jueguito: Esta función contiene la lógica general del tateti en sí. Imprime las indicaciones para los jugadores, hace análisis de la situación de la partida en base a llamadas a otras funciones, asigna los turnos y define cuando termina el juego devolviendo el mensaje final junto al tablero.

main: La función principal, es en esta donde se llama a todas las funciones anteriormente mencionadas para que se ejecute el juego, además tiene un papel fundamental para la gestión de los nombres de los jugadores y el uso de la memoria dinámica, donde solicita espacio determinado para una vez finalizado el juego, liberarlo, dejando así memoria libre.