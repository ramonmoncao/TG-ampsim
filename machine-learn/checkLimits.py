from loadDataSet import load_ltspice_txt

vg, vk, vout = load_ltspice_txt("dataset.txt")

print("--- LIMITES DO DATASET ---")
print(f"Vout Mínimo: {vout.min():.4f}")
print(f"Vout Máximo: {vout.max():.4f}")
print(f"Vgk Mínimo (vg-vk): {(vg-vk).min():.4f}")
print(f"Vgk Máximo (vg-vk): {(vg-vk).max():.4f}")