# Modulo Prolog

Lee los resultados en historial.csv y muestra los resultados

## Cargar

Es necesario tener SWI-Prolog instalado

cd Prolog
swipl Recomendar.pl

## Ejecutar

Una vez en la consola de Prolog, ejecuta:

?- cargar_datos.

## Funcionalidad

El programa carga datos de estudiantes desde los archivos CSV (cursos, prerrequisitos, historial e intereses) y permite hacer consultas sobre:

- `aprobado(Estudiante, Curso)` - Verifica si aprobó un curso
- `puede_llevar(Estudiante, Curso)` - Verifica si puede tomar un curso
- `recomendar_curso(Estudiante, Curso)` - Recomienda cursos disponibles
- `recomendar_por_interes(Estudiante, Curso)` - Recomienda según intereses
- `curso_bloqueado(Estudiante, Curso)` - Identifica cursos bloqueados por prerrequisitos