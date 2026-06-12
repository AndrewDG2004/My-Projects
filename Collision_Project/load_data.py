import numpy as np
import pandas as pd
import matplotlib.pyplot as plt

def load_mnist_data(train_path, test_path):
    
    train_data = pd.read_csv(train_path)
    X_train = train_data.iloc[:, 1:].values.astype(np.float32)
    y_train = train_data.iloc[:, 0].values.astype(np.int32)
    
    test_data = pd.read_csv(test_path)
    X_test = test_data.iloc[:, 1:].values.astype(np.float32)
    y_test = test_data.iloc[:, 0].values.astype(np.int32)
    
    return X_train, y_train, X_test, y_test

def preprocess_data(X_train, X_test):
    X_train = X_train / 255.0
    X_test = X_test / 255.0
    
    return X_train, X_test

def one_hot_encode(y, num_classes=10):
    return np.eye(num_classes)[y]

