:- use_module(library(csv)).

% ==========================================
% a) LECTURA DE ARCHIVOS CSV Y HECHOS
% ==========================================
:- dynamic curso/4.
:- dynamic prerrequisito/2.
:- dynamic historial/3.
:- dynamic interes/2.

cargar_datos :-
    retractall(curso(_,_,_,_)),
    retractall(prerrequisito(_,_)),
    retractall(historial(_,_,_)),
    retractall(interes(_,_)),
    
    csv_read_file('../data/cursos.csv', [_|Cursos], [functor(curso), arity(4)]),
    maplist(assertz, Cursos),
    
    csv_read_file('../data/prerrequisitos.csv', [_|Prerreqs], [functor(prerrequisito), arity(2)]),
    maplist(assertz, Prerreqs),
    
    csv_read_file('../data/historial.csv', [_|Historial], [functor(historial), arity(3)]),
    maplist(assertz, Historial),
    
    csv_read_file('../data/intereses.csv', [_|Intereses], [functor(interes), arity(2)]),
    maplist(assertz, Intereses),
    
    write('Base de conocimiento cargada exitosamente desde CSV.'), nl.

% ==========================================
% b) REGLA PARA VERIFICAR SI APROBÓ UN CURSO
% ==========================================
% Verifica si el estudiante aprobó un curso en específico (Nota >= 11).
aprobado(Estudiante, Curso) :-
    historial(Estudiante, Curso, Nota),
    Nota >= 11.

% ==========================================
% c) REGLA PARA VERIFICAR SI PUEDE LLEVAR UN CURSO
% ==========================================
% Un estudiante puede llevar un curso si existe, no lo ha aprobado y cumple los prerrequisitos.
puede_llevar(Estudiante, Curso) :-
    curso(Curso, _, _, _),
    \+ aprobado(Estudiante, Curso),
    forall(prerrequisito(Curso, Prerreq), aprobado(Estudiante, Prerreq)).

% ==========================================
% d) REGLA PARA RECOMENDAR CURSOS DISPONIBLES
% ==========================================
% Permite obtener los cursos que el estudiante está habilitado para llevar.
recomendar_curso(Estudiante, Curso) :-
    puede_llevar(Estudiante, Curso).

% ==========================================
% e) REGLA PARA IDENTIFICAR CURSOS BLOQUEADOS
% ==========================================
% Un curso está bloqueado si el estudiante no ha aprobado su prerrequisito.
curso_bloqueado(Estudiante, Curso) :-
    curso(Curso, _, _, _),
    prerrequisito(Curso, Prerreq),
    \+ aprobado(Estudiante, Prerreq).

% ==========================================
% f) REGLA PARA RECOMENDAR POR INTERÉS
% ==========================================
% Recomienda un curso disponible que coincida con el área de interés del estudiante.
recomendar_por_interes(Estudiante, Curso) :-
    interes(Estudiante, Area),
    curso(Curso, _, Area, _),
    puede_llevar(Estudiante, Curso).