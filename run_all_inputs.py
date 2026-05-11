import os
import subprocess
import shutil
import glob
import re

# Archivos c++
programa = ["main.cpp", "scanner.cpp", "token.cpp", "parser.cpp", "ast.cpp", "visitor.cpp"]

# Compilar
compile = ["g++"] + programa
print("Compilando:", " ".join(compile))
result = subprocess.run(compile, capture_output=True, text=True)

if result.returncode != 0:
    print("Error en compilación:\n", result.stderr)
    exit(1)

print("Compilación exitosa")

# Ejecutar
input_dir = "inputs"
output_dir = "outputs"
os.makedirs(output_dir, exist_ok=True)

# Detectar ejecutable según sistema
exe = "./a.exe" if os.name == 'nt' else "./a.out"

# Leer dinámicamente
inputs = glob.glob(os.path.join(input_dir, "input*.txt"))
inputs.sort()

if not inputs:
    print("No se encontraron inputs en el directorio:", input_dir)

for filepath in inputs:
    filename = os.path.basename(filepath)
    # Extraer numero de input para los archivos
    m = re.search(r'\d+', filename)
    i = m.group() if m else "X"

    print(f"Ejecutando {filename}")
    run_cmd = [exe, filepath]
    result = subprocess.run(run_cmd, capture_output=True, text=True)

    # Guardar stdout y stderr
    output_file = os.path.join(output_dir, f"output{i}.txt")
    with open(output_file, "w", encoding="utf-8") as f:
        f.write("=== STDOUT ===\n")
        f.write(result.stdout)
        f.write("\n=== STDERR ===\n")
        f.write(result.stderr)

    # Archivos generados
    tokens_file = os.path.join(input_dir, f"{filename.split('.')[0]}_tokens.txt")
    ast_file = "ast.dot"

    if os.path.isfile(tokens_file):
        dest_tokens = os.path.join(output_dir, f"tokens_{i}.txt")
        shutil.move(tokens_file, dest_tokens)

    if os.path.isfile(ast_file):
        dest_ast = os.path.join(output_dir, f"ast_{i}.dot")
        shutil.move(ast_file, dest_ast)

        # Convertir a PNG
        output_img = os.path.join(output_dir, f"ast_{i}.png")
        dot_cmd = ["dot", "-Tpng", dest_ast, "-o", output_img]
        try:
            subprocess.run(dot_cmd, capture_output=True, text=True)
        except Exception as e:
            print("No se pudo correr graphviz. Asegurese de tenerlo instalado.")