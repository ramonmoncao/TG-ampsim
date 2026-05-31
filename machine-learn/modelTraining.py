import tensorflow as tf
from tensorflow.keras.models import Sequential
from tensorflow.keras.layers import Dense, Input
import numpy as np
import matplotlib.pyplot as plt
import os

from loadDataSet import build

if __name__ == "__main__":
    X, Y = build("dataset.txt")

    print(f"X range: {X.min():.4f} a {X.max():.4f}")
    print(f"Y range: {Y.min():.4f} a {Y.max():.4f}")

    plt.figure(figsize=(8, 4))
    plt.scatter(X * 5.0, Y, s=1, alpha=0.5)
    plt.xlabel("Vgk (V)")
    plt.ylabel("Saída normalizada (Y)")
    plt.grid(True)
    plt.tight_layout()
    plt.savefig("dataset_check.png")
    plt.show()
    print("Salvo: dataset_check.png — verifique antes de continuar!")

    model = Sequential([
        Input(shape=(1,), name="input_1"),
        Dense(64, activation="tanh"),
        Dense(64, activation="tanh"),
        Dense(32, activation="tanh")
    ])

    model.compile(
        optimizer=tf.keras.optimizers.Adam(learning_rate=1e-3),
        loss=tf.keras.losses.Huber()
    )

    print("Treinando...")
    model.fit(X, Y, epochs=400, batch_size=32, validation_split=0.1, verbose=1)

    test_vgk = np.linspace(X.min(), X.max(), 100).reshape(-1, 1)
    test_pred  = model.predict(test_vgk, verbose=0)
    plt.figure(figsize=(8, 4))
    plt.plot(test_vgk * 5.0, test_pred)
    plt.xlabel("Vgk (V)")
    plt.ylabel("Saída normalizada")
    plt.title("Resposta do modelo treinado")
    plt.grid(True)
    plt.tight_layout()
    plt.savefig("model_response_check.png")
    plt.show()

    @tf.function(input_signature=[tf.TensorSpec(shape=[None, 1], dtype=tf.float32, name="input_1")])
    def serving_fn(x):
        return model(x)

    model_path = "triode_model"
    tf.saved_model.save(model, model_path, signatures={'serving_default': serving_fn})

    print(f"\nModelo salvo em: {os.path.abspath(model_path)}")