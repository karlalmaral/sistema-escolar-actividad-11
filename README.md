# Sistema Escolar - Actividad 11: Composición

Undécima actividad del curso de POO en C++. Se aplica **composición**: un
`Alumno` contiene objetos `Materia` y `Calificacion` (relación "tiene un").

## 🎯 Temas

- Composición (objetos dentro de objetos).
- Orden de declaración de clases.
- Búsqueda lineal dentro de un objeto.

## 📋 Ejercicio

Crear las clases `Materia` y `Calificacion`, y agregarlas a la clase `Alumno`:

```text
Alumno
 ├── nombre
 ├── edad
 ├── Materia[10]
 └── Calificacion[10]
```

Agregar opciones al menú:

- Agregar materia
- Registrar calificación
- Mostrar historial académico

## 🗂️ Estructura

```text
actividad-11/
├── src/
│   └── main.cpp
├── Makefile
├── README.md
└── .gitignore
```

## 🚀 Compilar y ejecutar

```bash
make
./programa
```

## 🧠 Notas de implementación

- Orden de declaración: `Materia` → `Calificacion` → `Alumno` (la clase
  contenida debe existir antes que la contenedora).
- `Alumno` guarda `Materia materias[10]` y `Calificacion calificaciones[10]`,
  junto con sus contadores `numMaterias` y `numCalificaciones`.
- `buscarMateria()` localiza una materia por su clave.
- `registrarCalificacion()` valida que la materia exista antes de registrar la
  nota y recalcula el promedio del alumno.
- `mostrarHistorial()` recorre las materias y muestra la nota asociada a cada
  una (o "sin calificacion" si aún no tiene).
- No se imprimen trazas en los constructores de `Materia`/`Calificacion` para
  no saturar la consola (cada `Alumno` crea 10 + 10 de esos objetos).

## 🖥️ Ejemplo de ejecución (historial)

```text
--- Historial academico de Ana ---
- Programacion (PROG01, 4 creditos): 9
- Matematicas (MAT01, 3 creditos): sin calificacion
```

## 👤 Autor

Karla Almaral — karlaracely.almaral@icloud.com

## 📄 Licencia

Uso académico.
