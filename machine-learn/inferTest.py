import tensorflow as tf
import numpy as np

VOUT_MIN = 78.7427
VOUT_MAX = 199.9980
VGK_SCALE = 5.0

# 2. Carregar o modelo
model_path = "triode_model"
try:
    imported = tf.saved_model.load(model_path)
    infer = imported.signatures['serving_default']
    print("✅ Modelo carregado com sucesso!")
except Exception as e:
    print(f"❌ Erro ao carregar: {e}")
    exit()

test_vgk_bruto = np.linspace(-5.0, 1.0, 15).astype(np.float32).reshape(-1, 1)

print("\n--- TESTE DE INFERÊNCIA CORRIGIDO ---")
print(f"{'Vgk (Real)':>12} | {'Saída (Norm)':>12} | {'Vout (Volts)':>15}")
print("-" * 45)

for val_bruto in test_vgk_bruto:
    val_norm = val_bruto / VGK_SCALE
    
    input_tensor = tf.convert_to_tensor([val_norm], dtype=tf.float32)
    
    prediction = infer(input_1=input_tensor)
    
    output_key = list(prediction.keys())[0]
    res_norm = prediction[output_key].numpy()[0][0]
    
    res_volts = ((res_norm + 1.0) / 2.0) * (VOUT_MAX - VOUT_MIN) + VOUT_MIN
    
    status = ""
    if res_norm > 1.05 or res_norm < -1.05:
        status = "⚠️ (Extrapolando)"

    print(f"{val_bruto[0]:12.4f} | {res_norm:12.4f} | {res_volts:15.4f} {status}")

print("-" * 45)