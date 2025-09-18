import pandas as pd
import numpy as np
from sklearn.model_selection import train_test_split
import tensorflow as tf

# Usage: place air_data.csv in this folder with columns:
# pm2_5,pm10,co2,tvoc,temp,hum,label

df = pd.read_csv("air_data.csv")
X = df[["pm2_5","pm10","co2","tvoc","temp","hum"]].values.astype(np.float32)
y = df["label"].values.astype(np.float32)

X_train, X_test, y_train, y_test = train_test_split(X, y, test_size=0.2, random_state=42)

model = tf.keras.Sequential([
    tf.keras.layers.Input(shape=(6,)),
    tf.keras.layers.Dense(32, activation='relu'),
    tf.keras.layers.Dense(16, activation='relu'),
    tf.keras.layers.Dense(1, activation='sigmoid')
])
model.compile(optimizer='adam', loss='binary_crossentropy', metrics=['accuracy'])
model.fit(X_train, y_train, epochs=50, validation_data=(X_test, y_test))

model.save("air_model.h5")

# Convert to TFLite (quantized INT8 preferred for ESP32)
converter = tf.lite.TFLiteConverter.from_keras_model(model)
converter.optimizations = [tf.lite.Optimize.DEFAULT]

def representative_dataset():
    for i in range(min(200, len(X_train))):
        yield [X_train[i:i+1].astype(np.float32)]

converter.representative_dataset = representative_dataset
tflite_model = converter.convert()
open("air_model.tflite", "wb").write(tflite_model)

print("Saved air_model.h5 and air_model.tflite")


