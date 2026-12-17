import matplotlib.pyplot as plt
import numpy as np
import argparse
from PIL import Image

def leer_ppm(filename):
    """Lee una imagen en formato PPM (P3 o P6)"""
    try:
        img = Image.open(filename)
        return np.array(img)
    except Exception as e:
        print(f"Error al leer {filename}: {e}")
        return None

def calcular_estadisticas(imagen):
    """Calcula estadísticas de la imagen"""
    return {
        'promedio': np.mean(imagen),
        'desviacion': np.std(imagen),
        'minimo': np.min(imagen),
        'maximo': np.max(imagen)
    }

def es_escala_grises(imagen):
    """Verifica si la imagen está en escala de grises"""
    if len(imagen.shape) == 3:
        r, g, b = imagen[:,:,0], imagen[:,:,1], imagen[:,:,2]
        return np.array_equal(r, g) and np.array_equal(g, b)
    return True

def visualizar_comparacion(img_original, img_procesada):
    """Visualiza y compara dos imágenes"""
    
    # Crear figura con 4 subplots
    fig, axes = plt.subplots(2, 3, figsize=(15, 10))
    fig.suptitle('Análisis Comparativo: Original vs Escala de Grises', 
                 fontsize=16, fontweight='bold')
    
    # --- FILA 1: IMÁGENES COMPLETAS ---
    
    # Imagen original
    axes[0, 0].imshow(img_original)
    axes[0, 0].set_title('Imagen Original (RGB)', fontsize=12, fontweight='bold')
    axes[0, 0].axis('off')
    
    # Imagen procesada
    axes[0, 1].imshow(img_procesada, cmap='gray')
    axes[0, 1].set_title('Imagen en Escala de Grises', fontsize=12, fontweight='bold')
    axes[0, 1].axis('off')
    
    # Diferencia absoluta
    if len(img_original.shape) == 3 and len(img_procesada.shape) == 3:
        # Convertir original a gris para comparar
        img_original_gris = np.mean(img_original, axis=2).astype(np.uint8)
        img_procesada_gris = np.mean(img_procesada, axis=2).astype(np.uint8)
        diferencia = np.abs(img_original_gris.astype(int) - img_procesada_gris.astype(int))
        axes[0, 2].imshow(diferencia, cmap='hot')
        axes[0, 2].set_title('Mapa de Diferencias', fontsize=12, fontweight='bold')
        axes[0, 2].axis('off')
    else:
        axes[0, 2].text(0.5, 0.5, 'No aplicable', ha='center', va='center')
        axes[0, 2].axis('off')
    
    # --- FILA 2: ANÁLISIS ---
    
    # Histograma original
    axes[1, 0].set_title('Histograma RGB Original', fontsize=12, fontweight='bold')
    if len(img_original.shape) == 3:
        colors = ('r', 'g', 'b')
        labels = ('Rojo', 'Verde', 'Azul')
        for i, (color, label) in enumerate(zip(colors, labels)):
            hist, bins = np.histogram(img_original[:,:,i].flatten(), bins=256, range=(0,256))
            axes[1, 0].plot(bins[:-1], hist, color=color, alpha=0.7, label=label)
        axes[1, 0].legend()
    else:
        hist, bins = np.histogram(img_original.flatten(), bins=256, range=(0,256))
        axes[1, 0].plot(bins[:-1], hist, color='black')
    axes[1, 0].set_xlabel('Intensidad de Pixel')
    axes[1, 0].set_ylabel('Frecuencia')
    axes[1, 0].grid(True, alpha=0.3)
    
    # Histograma procesado
    axes[1, 1].set_title('Histograma Escala de Grises', fontsize=12, fontweight='bold')
    if len(img_procesada.shape) == 3:
        img_procesada_gris = img_procesada[:,:,0]  # Tomar un canal (todos son iguales)
    else:
        img_procesada_gris = img_procesada
    hist, bins = np.histogram(img_procesada_gris.flatten(), bins=256, range=(0,256))
    axes[1, 1].plot(bins[:-1], hist, color='gray', linewidth=2)
    axes[1, 1].set_xlabel('Intensidad de Pixel')
    axes[1, 1].set_ylabel('Frecuencia')
    axes[1, 1].grid(True, alpha=0.3)
    
    # Tabla de estadísticas
    axes[1, 2].axis('off')
    stats_original = calcular_estadisticas(img_original)
    stats_procesada = calcular_estadisticas(img_procesada)
    
    tabla_texto = f"""
    ESTADÍSTICAS COMPARATIVAS
    {'='*35}
    
    IMAGEN ORIGINAL:
    • Promedio:     {stats_original['promedio']:.2f}
    • Desv. Est.:   {stats_original['desviacion']:.2f}
    • Rango:        [{stats_original['minimo']}, {stats_original['maximo']}]
    
    IMAGEN PROCESADA:
    • Promedio:     {stats_procesada['promedio']:.2f}
    • Desv. Est.:   {stats_procesada['desviacion']:.2f}
    • Rango:        [{stats_procesada['minimo']}, {stats_procesada['maximo']}]
    
    VERIFICACIÓN:
    • Es escala de grises: {"✓ SÍ" if es_escala_grises(img_procesada) else "✗ NO"}
    • Dimensiones: {img_procesada.shape[0]}x{img_procesada.shape[1]}
    """
    
    axes[1, 2].text(0.1, 0.5, tabla_texto, fontsize=10, family='monospace',
                    verticalalignment='center')
    
    plt.tight_layout()
    plt.savefig('comparacion_analisis.png', dpi=300, bbox_inches='tight')
    print("✓ Gráfica guardada como 'comparacion_analisis.png'")
    

def main(archivo_original, archivo_procesado):
    print("="*60)
    print("  ANÁLISIS DE PROCESAMIENTO DE IMÁGENES CON OPENMP")
    print("="*60)
    print()
    
    # Archivos a analizar
    # archivo_original = "banana_01_test_preprocess.ppm"
    # archivo_procesado = "salida.ppm"
    
    # Leer imágenes
    print(f"Cargando imagen original: {archivo_original}")
    img_original = leer_ppm(archivo_original)
    
    print(f"Cargando imagen procesada: {archivo_procesado}")
    img_procesada = leer_ppm(archivo_procesado)
    
    if img_original is None or img_procesada is None:
        print("Error: No se pudieron cargar las imágenes")
        return
    
    print()
    print("Información de las imágenes:")
    print(f"  Original:   {img_original.shape} - Tipo: {img_original.dtype}")
    print(f"  Procesada:  {img_procesada.shape} - Tipo: {img_procesada.dtype}")
    print()
    
    # Generar visualización
    print("Generando visualización comparativa...")
    visualizar_comparacion(img_original, img_procesada)

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Programa que lee PPMS y los muestra y analisa sus datos.")
    # Define arguments
    parser.add_argument("--img_original", type=str, required=True, help="Imagen original en formato .ppm")
    parser.add_argument("--img_procesada", type=str, required=True, help="Imagen procesada en formato .ppm")

    args = parser.parse_args()

    main(args.img_original, args.img_procesada)