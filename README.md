# Proyecto: Sistema de Distribución Café Don Virginio

Sistema para administrar los pedidos del emprendimiento de distribución de Café Don Virginio, producido en la sierra. El programa carga los pedidos desde un archivo, los ordena, permite consultarlos, agregarlos y eliminarlos, y guarda los cambios.

## Descripción del avance 1
Se modeló el pedido con la clase `Pedido` y se hizo un programa interactivo en C++ con los pedidos dentro de un `std::vector<Pedido>`, ordenados por monto total con el `mergeSort` de la clase `Sorts<T>`.

## Descripción del avance 2
Los pedidos ya no están escritos en el código: se leen de `pedidos.csv` y se guardan en una lista doblemente encadenada (`DList<Pedido>`, en `dlist.h`). Se agregaron consultas para buscar por ID, ver los pedidos de un cliente y ver el primer y el último pedido registrados.

### Cambios sobre el primer avance
1. Los datos se cargan desde `pedidos.csv` en lugar de estar escritos en `main.cpp`, para poder cambiarlos sin recompilar.
2. Los pedidos se guardan en una `DList` y no en un `vector`, porque se registran con el tiempo: la lista agrega al final en $O(1)$ sin copiar memoria y conserva el orden de registro. El `vector` quedó solo como copia temporal para ordenar, ya que `Sorts<T>` trabaja con vectores.
3. Se agregaron las consultas por ID, por cliente y de primer y último pedido.
4. El menú lee la opción como texto. En el avance 1, escribir una letra causaba un ciclo infinito; ahora muestra "Opcion invalida.".
5. Se hicieron ajustes al `dlist.h`: se definió `getLast()`, que estaba declarado pero sin definir; `remove(int)` ahora actualiza `tail` cuando se borra el último nodo; y se quitó `exception.h`.

## Descripción del avance 3
Es la aplicación completa: carga, organiza, consulta y guarda los pedidos. Se agregó la opción de agregar un pedido (6), eliminar por ID (7), guardar en `pedidos.csv` (8) y exportar un reporte ordenado (9). Además, el programa avisa si se sale con cambios sin guardar y usa un índice AVL por ID (`avl.h`).

### Cambios sobre el segundo avance
1. Se agregó la escritura de archivos (`guardarPedidos` y `exportarOrdenados`, con `std::ofstream`). Sin ella, un pedido nuevo había que escribirlo a mano en el CSV.
2. Se pueden agregar y eliminar pedidos desde el menú. Cada dato se valida (ID entero mayor a 0 y no repetido, textos sin comas, fecha `AAAA-MM-DD`, kg mayores a 0, total no negativo) para que lo guardado siempre se pueda volver a leer.
3. Se agregó un índice AVL por ID (`AVL<IndicePedido>`; la clase `IndicePedido` está en `Pedido.h`). En el avance 2, buscar por ID o comprobar que un ID no estuviera repetido costaba $O(n)$. Se eligió un AVL y no un BST porque los IDs se registran en orden creciente y un BST se volvería una lista; el AVL garantiza $O(\log n)$.
4. Se añadió el `avl.h` de clase.
5. La carga rechaza los IDs repetidos del archivo, para que la lista y el índice no se desincronicen.
6. Salir ahora es la opción 0.

## Instrucciones para compilar el avance de proyecto
Los archivos `main.cpp`, `Pedido.h`, `Sorts.h`, `dlist.h`, `avl.h` y `pedidos.csv` deben estar en la misma carpeta. Ejecuta:

`g++ main.cpp -std=c++11 -o tercer_avance`

## Instrucciones para ejecutar el avance de proyecto
Desde la carpeta que contiene `pedidos.csv` (el programa lo lee al iniciar y lo sobrescribe al guardar), ejecuta:

`./tercer_avance`

## Descripción de las entradas del avance de proyecto
El programa lee `pedidos.csv`, con un pedido por línea y los campos separados por comas:

```text
id,cliente,fecha,tipoCafe,cantidadKg,total
101,Cafeteria El Centro,2026-08-10,Molido,15.5,3875.00
102,Abarrotes Don Pedro,2026-08-12,Grano,5.0,1150.00
```

El `id` es un entero mayor a 0 y no se repite. El `cliente` y el `tipoCafe` (`Molido` o `Grano`) son texto sin comas. La `fecha` va como `AAAA-MM-DD`, la `cantidadKg` es un decimal mayor a 0 y el `total` es un decimal mayor o igual a 0, en pesos. Las líneas vacías se ignoran. Las que tienen campos faltantes, números inválidos o un `id` que ya se cargó se omiten, y el programa informa cuántas fueron.

En el menú, el usuario escribe el número de la opción y, según ésta, un ID (opciones 3 y 7), el nombre de un cliente o parte de él respetando mayúsculas (opción 4), o los seis datos de un pedido nuevo, uno por línea (opción 6).

## Descripción de las salidas del avance de proyecto
Al iniciar, el programa dice cuántos pedidos cargó y muestra el menú. Cada opción responde así:

- Opción 1: muestra los pedidos en el orden de registro.
- Opción 2: muestra los pedidos de menor a mayor `total`, por ejemplo `ID: 104 | Cliente: Maria Elena Gomez | Fecha: 2026-08-15 | Tipo: Molido | Kg: 2 | Total: $500`.
- Opción 3: muestra el pedido con ese ID, o `No existe un pedido con el ID 999.`
- Opción 4: muestra los pedidos cuyo cliente contiene el texto escrito, o avisa que no hay.
- Opción 5: muestra el primer y el último pedido registrados.
- Opción 6: agrega el pedido y lo confirma, o indica qué dato es inválido.
- Opción 7: elimina el pedido con ese ID, o indica que no existe.
- Opción 8: reescribe `pedidos.csv` con los pedidos actuales y dice cuántos guardó.
- Opción 9: crea `reporte_ordenado.csv`, con las mismas columnas y ordenado de menor a mayor `total`.
- Opción 0: termina el programa y avisa si hay cambios sin guardar. Cualquier otro valor muestra `Opcion invalida.`

## Desarrollo de competencias

### SICT0301: Evalúa los componentes
En todo el análisis, $n$ es el número de pedidos. Como cada dato de una línea del CSV o escrito por el usuario tiene un largo acotado, convertirlo o revisarlo se considera $O(1)$.

#### Hace un análisis de complejidad correcto y completo para los algoritmos de ordenamiento usados en el programa.
El programa usa Merge Sort (`Sorts.h`), que es $O(n \log n)$. El componente $\log n$ sale de `mergeSplit`, que parte el vector por la mitad en cada llamada, así que hay $\log_2 n$ niveles de división. El componente $n$ sale de `mergeArray`, que en cada nivel mezcla las sublistas con un `while` que compara y un `for` que copia; entre todas las sublistas de un nivel suman $n$ elementos, por lo que cada nivel es $O(n)$. En total, $\log_2 n \times O(n) = O(n \log n)$.

Esto vale para los tres casos. En el mejor caso (datos ya ordenados) no hay parada anticipada, porque el algoritmo siempre divide hasta el final. En el caso promedio y en el peor, el número de niveles es el mismo porque se divide por posición y no por el valor de los datos. Los tres son $O(n \log n)$.

En espacio, `mergeSort` copia el vector (`v`) y crea uno auxiliar (`tmp`), cada uno de $n$ elementos, y la recursión llega a $\log_2 n$ niveles, así que usa $O(n)$ de espacio extra.

Considero que desarrollé este criterio porque puedo explicar de dónde sale cada factor de $O(n \log n)$ y por qué no cambia entre el mejor, el promedio y el peor caso, y no solo dar el resultado. Se puede observar en `mergeSplit` y `mergeArray` de `Sorts.h` y en las opciones 2 y 9 del menú.

#### Hace un análisis de complejidad correcto y completo de todas las estructuras de datos y cada uno de sus usos en el programa.
El programa usa tres estructuras: la lista `DList<Pedido>` como almacenamiento principal, el árbol `AVL<IndicePedido>` como índice por ID y un `std::vector<Pedido>` temporal para ordenar.

**Funciones de `dlist.h`.** Son $O(1)$ en los tres casos el constructor de `DList`, los de `DLink`, `empty`, `length`, `getFirst`, `getLast`, `addFirst`, `add`, `removeFirst` y todas las funciones del iterador `DListIterator` (constructor, `begin`, `end`, `operator()`, `++` y `operator=`). El programa usa `empty` y `getFirst`/`getLast` (opción 5), `add` (carga y opción 6) y el iterador (todos los recorridos).

`get`, `set`, `contains` e `indexOf` recorren la lista hasta la posición o el valor buscado: $O(1)$ en el mejor caso (está al inicio) y $O(n)$ en el caso promedio y en el peor (está al final o no está). El programa no las usa. `remove(int)` tiene el mismo comportamiento ($O(1)$ si el índice es 0, porque llama a `removeFirst`, y $O(n)$ en los demás) y lo usa la opción 7.

`clear`, `~DList`, `toString`, el constructor de copia y `operator=` recorren toda la lista: $O(n)$ en los tres casos. El programa solo usa `~DList` al salir. Las funciones `addBefore`, `addAfter`, `removeCurrent`, `lastIndexOf`, `removeFirstOcurrence` y `removeLastOcurrence` tienen el cuerpo vacío, así que son $O(1)$ pero no hacen su trabajo; el programa no las usa. `removeLast` está declarada sin definición. Recorrer toda la lista con el iterador cuesta $O(n)$, que son $n$ pasos de $O(1)$.

**Funciones de `avl.h`.** Como cada nodo cumple $\lvert balance \rvert \leq 1$, la altura $h$ del árbol es $O(\log n)$. Las funciones `update`, `balance_tree`, las cuatro rotaciones, los constructores y `empty` son $O(1)$. `find` (en `Node` y en `AVL`, con sus dos versiones) es $O(1)$ en el mejor caso (el ID está en la raíz) y $O(\log n)$ en el promedio y en el peor, porque baja a lo más $h$ niveles. `add` y `remove` son $O(\log n)$ en el promedio y en el peor caso, y $O(1)$ en el mejor (por ejemplo, agregar a un árbol vacío).

`add` y `remove` son $O(\log n)$ aunque rebalanceen: cada llamada recursiva baja un nivel (a lo más $h$ llamadas) y al regresar hace a lo más una rotación de $O(1)$. En `remove` de un nodo con dos hijos se busca además el predecesor, que es $O(h)$ y no cambia el resultado. `removeChilds`, `removeAll` y `~AVL` recorren todo el árbol ($O(n)$), igual que `inorder` y `preorder`, que el programa no usa. Todas las funciones de `IndicePedido` (`Pedido.h`, línea 88) son $O(1)$.

**Cada uso en el programa.**
- Cargar el archivo (`cargarPedidos`, línea 49): por cada una de las $n$ líneas se hace un `find`, un `add` en el AVL y un `add` en la lista, así que es $O(n \log n)$ en los tres casos.
- Opción 1 (`imprimirLista`, línea 80): $O(n)$.
- Opción 2: `aVector` (línea 90) copia la lista a un vector en $O(n)$ y `mergeSort` ordena en $O(n \log n)$, por lo que en total es $O(n \log n)$.
- Opción 3 (`buscarPorId`, línea 113): un `find` del AVL. Mejor caso $O(1)$ (el ID está en la raíz); promedio y peor caso $O(\log n)$.
- Opción 4 (`pedidosDeCliente`, línea 123): recorre la lista completa, $O(n)$.
- Opción 5 (líneas 357 y 358): `getFirst` y `getLast`, $O(1)$.
- Opción 6 (`leerNuevoPedido`, línea 169, más los `add`): el `find` del AVL comprueba el ID en $O(\log n)$, y después `add` de la lista es $O(1)$ y `add` del AVL $O(\log n)$. Mejor caso $O(1)$ (un dato inválido o un ID repetido que está en la raíz); promedio y peor caso $O(\log n)$. En el avance 2 esta operación era $O(n)$, porque comprobar el ID recorría la lista.
- Opción 7: el `find` del AVL cuesta $O(\log n)$ y, si el ID no existe, ahí termina. Si existe, `posicionDeId` (línea 154) recorre la lista hasta encontrarlo y `remove(int)` vuelve a recorrerla hasta esa posición, y después `remove` del AVL es $O(\log n)$. El mejor caso es $O(\log n)$ (el pedido es el primero de la lista o el ID no existe); el promedio y el peor son $O(n)$. Eliminar sigue dominado por la lista, que no sabe en qué posición está un ID sin recorrerse.
- Opción 8 (`guardarPedidos`, línea 219): $O(n)$.
- Opción 9 (`exportarOrdenados`, línea 241): copia, ordena y escribe, $O(n \log n)$.
- Opción 0: se ejecutan `~DList` y `~AVL`, $O(n)$.

El `vector` de `aVector` se arma con $n$ `push_back`, de $O(1)$ amortizado, por lo que su construcción es $O(n)$.

**Espacio de las estructuras.** La lista guarda $n$ nodos, el AVL guarda $n$ nodos (cada uno con una copia del pedido) y el vector temporal guarda $n$ pedidos, además de los $2n$ elementos que usa `mergeSort`. Las operaciones del AVL son recursivas y usan una pila de $O(h) = O(\log n)$.

Considero que desarrollé este criterio porque analicé cada función de `DList` y de `AVL`, incluso las que el programa no usa, y cada uso en `main.cpp` con su mejor, promedio y peor caso. El análisis me sirvió para mejorar el programa: al ver que comprobar un ID repetido costaba $O(n)$ en la opción 6, agregué el índice AVL y bajó a $O(\log n)$. Se puede observar en `dlist.h`, `avl.h` y en las opciones 3, 6 y 7.

#### Hace un análisis de complejidad correcto y completo para todos los demás componentes del programa y determina la complejidad final del programa.
Los demás componentes son funciones de tiempo constante. De `Pedido.h`, los constructores, los `get`, `toString` y los operadores `<`, `>`, `<=`, `>=` (que comparan un solo número) son $O(1)$, igual que todas las funciones de `IndicePedido`. De `main.cpp`, son $O(1)$ en los tres casos `aEntero` y `aDecimal` (líneas 11 y 17, convierten un texto corto con `stringstream`), `leerPedido` (línea 23, separa seis campos y convierte tres), `claveDeId` (línea 45), `fechaValida` y `textoValido` (líneas 138 y 150, revisan 10 caracteres o buscan una coma), `escribirPedido` (línea 213, escribe una línea) y `mostrarMenu` y `leerOpcion` (líneas 262 y 277). La excepción es `posicionDeId` (línea 154), que recorre la lista hasta encontrar el ID: $O(1)$ en el mejor caso y $O(n)$ en el promedio y en el peor.

**Complejidad final del programa.** En tiempo, la carga inicial cuesta $O(n \log n)$. Buscar por ID y agregar un pedido (opciones 3 y 6) son $O(\log n)$. Mostrar, buscar por cliente, guardar y salir (opciones 1, 4, 8 y 0) son $O(n)$, y eliminar (opción 7) también, salvo que el ID no exista, caso en el que es $O(\log n)$. Ver el primer y el último pedido (opción 5) es $O(1)$. Ordenar y exportar (opciones 2 y 9) son $O(n \log n)$. Como domina el término mayor, **la complejidad temporal final del programa es $O(n \log n)$**, que viene de Merge Sort y de la carga inicial con el índice AVL; ninguna otra operación la supera. Merge Sort no mejora aunque los pedidos ya estén ordenados. Si en una sesión se hacen $k$ operaciones, el peor caso es $O(n \log n + k \cdot n \log n)$.

En espacio, las operaciones del menú usan $O(1)$ de espacio extra, salvo las del AVL ($O(\log n)$ de pila) y las que ordenan (opciones 2 y 9), que usan $O(n)$ para la copia y el vector auxiliar. **El espacio total es $O(n)$**: la lista, el AVL y la copia para ordenar son cada una de tamaño proporcional a $n$, y sumar un número fijo de ellas sigue siendo $O(n)$.

Considero que desarrollé este criterio porque, al combinar los análisis anteriores, puedo determinar el costo de cada función completa del programa y su complejidad final en tiempo y en espacio, y reconozco qué parte la determina. Se puede observar en `cargarPedidos`, `leerNuevoPedido`, `posicionDeId` y en las funciones auxiliares de `main.cpp`.

### SICT0302: Toma decisiones
#### Selecciona un algoritmo de ordenamiento adecuado al problema y lo usa correctamente.
Se compararon los algoritmos de la clase `Sorts` para ordenar $n$ pedidos por su total. Burbuja y Selección son $O(n^2)$ en los tres casos, porque sus ciclos no se detienen antes aunque el vector ya esté ordenado. Inserción es $O(n)$ en el mejor caso (datos ya ordenados) y $O(n^2)$ en el promedio y en el peor. Merge Sort es $O(n \log n)$ en los tres casos.

Con 10,000 pedidos, $n^2$ es 100,000,000 y $n \log_2 n$ es aproximadamente 132,877, es decir, unas 750 veces menos operaciones. Se eligió Merge Sort porque los pedidos llegan en el orden de registro y no ordenados por total, así que Inserción no alcanza su mejor caso, y porque Merge Sort divide por posición y no por el valor de los datos, de modo que ningún orden de entrada cambia su complejidad. Es $O(n)$ de espacio extra, que es aceptable para este volumen de datos. Se usa correctamente: se ordena una copia de los pedidos (`aVector` y `mergeSort`), así que la lista conserva el orden de registro para la opción 1 y para el primer y el último pedido.

Considero que desarrollé este criterio porque no elegí Merge Sort solo por ser rápido: comparé los cuatro algoritmos de la clase en sus tres casos y tomé en cuenta cómo llegan los datos del negocio. Se puede observar en `imprimirOrdenados` y `exportarOrdenados`, que ordenan una copia para no alterar el orden de registro.

#### Selecciona una estructura de datos adecuada al problema y la usa correctamente.
Se eligió una `DList` como estructura principal y un AVL por ID como índice. Para decidirlo se compararon cuatro opciones: un vector, solo la `DList`, la `DList` con un BST como índice y la `DList` con un AVL como índice.

Agregar un pedido incluye comprobar que su ID no exista. Con el vector o con solo la lista eso obliga a recorrerlos, así que cuesta $O(n)$. Con un BST es $O(\log n)$ en promedio pero $O(n)$ en el peor caso, y con el AVL es $O(\log n)$ incluso en el peor caso. Buscar por ID tiene el mismo patrón: $O(n)$ con vector o lista sola (mejor caso $O(1)$), $O(\log n)$ promedio y $O(n)$ peor con un BST, y $O(\log n)$ en promedio y peor caso con el AVL. Ver el primer y el último pedido es $O(1)$ en todas las opciones, y buscar por cliente o recorrer todo cuesta $O(n)$ en todas. Eliminar por ID cuesta $O(n)$ en todas, porque hay que ubicar el pedido en la lista o en el vector.

La lista es adecuada como estructura principal porque los pedidos se registran con el tiempo: agrega al final en $O(1)$ sin reservar ni copiar memoria, conserva el orden de registro y da el primer y el último pedido en $O(1)$. El índice es un AVL y no un BST porque los IDs del negocio crecen en orden: en un BST cada pedido nuevo quedaría al final de una cadena, el árbol se volvería una lista y cargar $n$ pedidos costaría $O(n^2)$. El AVL se rebalancea con rotaciones y garantiza $O(\log n)$ también en el peor caso. Con 10,000 IDs crecientes su altura es 13, mientras que la de un BST sería 9,999.

De las demás estructuras vistas en clase, la pila y la fila solo permiten ver un extremo, así que buscar un pedido obligaría a sacarlos todos. El splay reacomoda el árbol en cada consulta y su $O(\log n)$ es amortizado, no garantizado por operación. El heap sirve para obtener el mayor o el menor, no para buscar un ID cualquiera. Los grafos no aplican, porque los pedidos no tienen relaciones entre sí que recorrer.

Tener dos estructuras implica que cada alta y cada baja se hace en la lista y en el índice, y por eso la carga rechaza los IDs repetidos. La limitación que queda es que eliminar sigue costando $O(n)$ por la lista. Las estructuras se usan correctamente: la lista y el AVL se llenan al cargar el archivo y en la opción 6, el AVL atiende las búsquedas por ID, el iterador recorre la lista y la opción 7 elimina el pedido de las dos.

Considero que desarrollé este criterio porque comparé cuatro opciones de estructura y descubrí que un BST se degenera con IDs crecientes, lo que me llevó a usar un AVL como índice junto a la lista. Se puede observar en `avl.h`, en `cargarPedidos` y en las opciones 3, 6 y 7 del menú.

### SICT0303: Implementa acciones científicas
#### Implementa mecanismos para consultar información de las estructuras correctos.
Hay cuatro consultas en el menú. La búsqueda por ID (`buscarPorId`, `main.cpp`, línea 113) usa el `find` del AVL en $O(\log n)$ y regresa el pedido o indica que no existe. La de pedidos de un cliente (`pedidosDeCliente`, línea 123) recorre la lista con el iterador e imprime los pedidos cuyo cliente contiene el texto, que puede ser el nombre completo o una parte. El primer y el último pedido (líneas 357 y 358) se obtienen con `getFirst()` y `getLast()` en $O(1)$. Los pedidos ordenados por total (`imprimirOrdenados`, línea 102) usan Merge Sort sobre una copia, sin alterar la lista. En todas se maneja el resultado vacío con un mensaje claro.

Considero que desarrollé este criterio porque cada consulta usa la estructura que mejor le conviene: el AVL para buscar por ID, y la lista para los pedidos de un cliente y el primero y el último. Se puede observar en `buscarPorId`, `pedidosDeCliente` y en las líneas 357 y 358 de `main.cpp`.

#### Implementa mecanismos de lectura de archivos para cargar datos a las estructuras de manera correcta.
`cargarPedidos` (línea 49) abre `pedidos.csv` con `std::ifstream`, ignora el encabezado y llama a `leerPedido` (línea 23) por cada línea. `leerPedido` separa los seis campos con `std::getline` y convierte los números con `aEntero` y `aDecimal`, que rechazan textos como `x` o `12abc`; además valida que el `id` y los kilogramos sean mayores a 0 y que el total no sea negativo. Cada pedido válido con un ID nuevo se agrega a la `DList` y al AVL. Las líneas inválidas o con un ID repetido no detienen la carga: se omiten y el programa informa cuántas fueron.

Considero que desarrollé este criterio porque el programa carga el CSV validando cada campo y no se rompe con líneas inválidas ni con IDs repetidos. Se puede observar en `cargarPedidos` y `leerPedido`.

#### Implementa mecanismos de escritura de archivos para guardar los datos de las estructuras de manera correcta.
Hay dos funciones que escriben con `std::ofstream`, y las dos usan `escribirPedido` (línea 213), que escribe un pedido como una línea del CSV con sus seis campos separados por comas. `guardarPedidos` (línea 219, opción 8) escribe el encabezado y recorre la `DList` con el iterador, un pedido por línea; regresa cuántos guardó, o `-1` si no pudo abrir o escribir el archivo, y `main` muestra el error. El AVL no se guarda porque se reconstruye al cargar. `exportarOrdenados` (línea 241, opción 9) ordena una copia con `mergeSort` y la escribe en `reporte_ordenado.csv`, sin alterar la lista.

El guardado es correcto por cinco razones. El formato escrito es el mismo que espera `cargarPedidos`, así que lo guardado se vuelve a cargar. `leerNuevoPedido` (línea 169) rechaza las comas y los números inválidos que romperían una línea. Con la lista vacía, el archivo queda solo con el encabezado y se recarga con 0 pedidos. Se comprueban `is_open` y el estado del flujo al escribir. Y el programa avisa al salir si hay cambios sin guardar.

Para probarlo se agregó un pedido, se intentó agregar uno con ID repetido y otro con una coma en el nombre, se eliminó el primer pedido, uno intermedio y el último, se guardó y se recargaron los mismos pedidos; también se eliminaron todos, se guardó y se recargó con 0 pedidos, y se comprobó el orden del reporte.

Considero que desarrollé este criterio porque lo que se guarda se puede volver a cargar igual: lo comprobé guardando y recargando, con la lista vacía y manejando los errores de escritura. Se puede observar en `guardarPedidos`, `exportarOrdenados` y `leerNuevoPedido`.

### SEG0701: Cultura digital
#### El producto entregado genera valor para un usuario final y se ejecuta sin errores.
Quien atiende el negocio puede registrar un pedido, quitar uno cancelado, encontrar un pedido por número o por cliente, ver los de mayor monto y llevarse un reporte ordenado en un archivo que abre cualquier hoja de cálculo. Los datos se conservan entre sesiones y no hace falta tocar el código.

El programa valida las opciones, los IDs, las fechas, los números y los textos (vacíos o con comas), no se cicla si se escribe texto donde va un número ni si la entrada termina de forma inesperada, avisa si no puede abrir o escribir un archivo y maneja la lista vacía en cada opción.

#### Cumple con las pautas éticas institucionales y no utiliza IA para sustituir el proceso de aprendizaje.
Durante todo el curso estuve en cada parte del proyecto trabajando con los algoritmos y estructuras vistos durante el curso y fui revisando el funcionamiento de cada parte del programa.

Las herramientas de apoyo utilizadas durante el desarrollo sirvieron para revisar, organizar y comprender mejor el proyecto, sin sustituir mi aprendizaje de los temas trabajados durante el curso.
