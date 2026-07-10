# Modulo C++ - Paradigma imperativo

Sistema Inteligente de Recomendacion Academica: registra cursos, prerrequisitos,
notas de estudiantes y areas de interes, y genera los archivos CSV que luego
leeran los modulos en Haskell y Prolog.

## Compilar

```bash
cd cpp
g++ -std=c++17 -Wall -Wextra -o sistema main.cpp
```

## Ejecutar

```bash
./sistema
```

Al iniciar, el programa carga un conjunto de datos base (8 cursos, 6
prerrequisitos, 2 estudiantes con 4 cursos cada uno, 4 intereses) y genera de
inmediato los archivos CSV en `../data/`:

- `data/cursos.csv`
- `data/prerrequisitos.csv`
- `data/historial.csv`
- `data/intereses.csv`

Estos archivos son la base comun que usaran los modulos de Haskell y Prolog,
por lo que **no deben moverse ni renombrarse** la carpeta `data/`.

## Menu

```
1. Registrar curso
2. Registrar prerrequisito
3. Registrar nota de estudiante
4. Registrar area de interes
5. Mostrar cursos registrados
6. Mostrar historial academico de un estudiante
7. Mostrar cursos aprobados de un estudiante
8. Mostrar cursos desaprobados de un estudiante
9. Mostrar reporte general de un estudiante
10. Generar/actualizar archivos CSV
0. Salir
```

Cada registro (opciones 1-4) valida los datos ingresados (por ejemplo, que el
curso exista antes de registrar un prerrequisito o una nota) y vuelve a
guardar automaticamente los 4 archivos CSV. La opcion 10 permite forzar la
regeneracion manual en cualquier momento.

Un curso se considera **aprobado** cuando la nota es mayor o igual a 11.
