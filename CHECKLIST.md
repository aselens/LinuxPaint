# LinuxPaint · Cambios experimentales inspirados en Paint de Windows 11

Rama `experimental/paint-windows-11` · 30 de diciembre de 2026

Cada casilla incluye el resultado que permite darla por terminada. Los ensayos de paridad con Windows quedan abiertos hasta observar la versión de referencia en un equipo real.

## Implementado y probado localmente

- [x] Mantener la corrección previa para escaneos grandes. Abrir un PNG sintético de 4961 × 7016 px sin reducirlo y restaurar el límite de Qt al terminar.
- [x] Añadir **Copiar capas visibles** en Editar y Selección con Ctrl + Mayús + C. Desactivar la acción sin selección y conservar Ctrl + C para copiar la capa activa.
- [x] Comprobar la composición con una capa oculta, huecos transparentes, selección rectangular, libre y flotante desplazada. Copiar debe mantener la selección.
- [x] Mostrar una referencia de grosor sobre el lienzo durante el arrastre del control. Al soltar, recuperar la vista previa al gesto sin alterar píxeles. La prueba automática usa el lápiz.
- [x] Incorporar el texto de la acción en ruso, español e inglés y regenerar los catálogos de Qt.

## P1 · Conservar el trabajo

- [ ] Avisar al guardar una imagen con varias capas si se perderá la posibilidad de editarlas por separado. Cancelar debe conservar el archivo y el estado de edición.
- [ ] Definir el formato de proyecto de LinuxPaint. Verificar por separado si es viable interoperar con .paint antes de ofrecer esa extensión.
- [ ] Añadir Guardar como proyecto y reapertura. Comprobar dimensiones, orden, nombres, visibilidad, transparencia y píxeles con dos capas y una tercera oculta.
- [ ] Separar exportación de imagen y guardado de proyecto. Exportar PNG o JPEG no debe sustituir la ruta del proyecto ni descartar cambios editables pendientes.
- [ ] Probar escritura fallida y proyecto incompleto. Mantener el documento abierto y la última copia válida.

## P2 · Herramientas, capas y navegación

- [ ] Probar la copia desde el teclado real, con selección invertida, girada, reflejada y parcialmente fuera del lienzo. Comparar el pegado en otra aplicación.
- [ ] Validar la referencia de grosor con pincel y goma a 25 %, 100 % y 400 %. Comprobar visibilidad sobre fondos claros y oscuros y con el lienzo desplazado.
- [ ] Evaluar fondo independiente en Capas y accesos Ctrl + Mayús + B y Ctrl + Mayús + H. Ocultarlo debe permitir exportar transparencia sin borrar trazos.
- [ ] Permitir introducir un porcentaje de zoom en la barra inferior. Probar 69 %, ajuste a ventana y vuelta al 100 % sin redimensionar la imagen.
- [ ] Comparar el relleno al 8 % y 18 % sobre una misma muestra. Verificar si conviene recordar grosor, opacidad y tolerancia por herramienta.

## P3 · Distribución y accesibilidad

- [ ] Medir la cinta a 900, 1100 y 1440 px y al 150 % de escala. Confirmar cuándo conviene contraer la galería de formas y mantener accesibles todas sus opciones.
- [ ] Revisar foco, selección y acciones deshabilitadas en temas claro y oscuro. Recorrer menús y paneles por teclado y comprobar dónde vuelve el foco al cerrarlos.
- [ ] Comparar los textos de los tres idiomas en ventana estrecha y comprobar que atajos y etiquetas sigan legibles.

## Antes de integrar

- [ ] Ejecutar las pruebas automáticas y una sesión gráfica interactiva con imágenes sintéticas. Registrar sistema, escala y resultados.
- [ ] Revisar el diff frente a main y decidir qué cambios integrar por separado, incluida la corrección previa de imágenes grandes.

Desde el directorio de esta rama se puede repetir la validación con

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build -j4
ctest --test-dir build --output-on-failure
```

Referencias de Microsoft sobre [tamaño, fondo y copia](https://blogs.windows.com/windows-insider/2024/03/13/paint-update-begins-rolling-out-to-windows-insiders/), [proyectos y opacidad](https://blogs.windows.com/windows-insider/2025/09/17/paint-snipping-tool-and-notepad-app-updates-begin-rolling-out-to-windows-insiders/) y [tolerancia](https://blogs.windows.com/windows-insider/2026/01/21/notepad-and-paint-updates-begin-rolling-out-to-windows-insiders/).
