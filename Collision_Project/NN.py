import numpy as np
import pandas as pd
import matplotlib.pyplot as plt

class DeepNeuralNetwork:
    def __init__(self, layer_dims, learning_rate=0.1, dropout_rate=0.1):
        self.layer_dims = layer_dims
        self.learning_rate = learning_rate
        self.dropout_rate = dropout_rate
        self.parameters = {}
        self.L = len(layer_dims) - 1
        
        for l in range(1, len(layer_dims)):
            self.parameters[f'W{l}'] = np.random.randn(layer_dims[l], layer_dims[l-1]) * np.sqrt(2.0 / layer_dims[l-1])
            self.parameters[f'b{l}'] = np.zeros((layer_dims[l], 1))
    
    def relu(self, Z):
        return np.maximum(0, Z)
    
    def relu_derivative(self, Z):
        return Z > 0
    
    def softmax(self, Z):
        exp_Z = np.exp(Z - np.max(Z, axis=0, keepdims=True))
        return exp_Z / np.sum(exp_Z, axis=0, keepdims=True)
    
    def forward_propagation(self, X, training=True):
        cache = {'A0': X}
        A = X
        
        for l in range(1, self.L):
            W = self.parameters[f'W{l}']
            b = self.parameters[f'b{l}']
            Z = np.dot(W, A) + b
            A = self.relu(Z)
        
            if training:
                D = np.random.rand(*A.shape) > self.dropout_rate
                A = A * D
                A = A / (1 - self.dropout_rate) 
                cache[f'D{l}'] = D
            
            cache[f'Z{l}'] = Z
            cache[f'A{l}'] = A
        
        W = self.parameters[f'W{self.L}']
        b = self.parameters[f'b{self.L}']
        Z = np.dot(W, A) + b
        A = self.softmax(Z)
        
        cache[f'Z{self.L}'] = Z
        cache[f'A{self.L}'] = A
        
        return A, cache
    
    def compute_cost(self, AL, Y):
        
        m = Y.shape[1]
        cost = -np.sum(Y * np.log(AL + 1e-8)) / m
        return cost
    
    def backward_propagation(self, X, Y, cache):
        grads = {}
        m = X.shape[1]

        dZ = cache[f'A{self.L}'] - Y
        
        grads[f'dW{self.L}'] = np.dot(dZ, cache[f'A{self.L-1}'].T) / m
        grads[f'db{self.L}'] = np.sum(dZ, axis=1, keepdims=True) / m
        
        dA_prev = np.dot(self.parameters[f'W{self.L}'].T, dZ)
        
        for l in reversed(range(1, self.L)):
            dZ = dA_prev * self.relu_derivative(cache[f'Z{l}'])
            
            if f'D{l}' in cache:
                dZ = dZ * cache[f'D{l}']
                dZ = dZ / (1 - self.dropout_rate)
            
            grads[f'dW{l}'] = np.dot(dZ, cache[f'A{l-1}'].T) / m
            grads[f'db{l}'] = np.sum(dZ, axis=1, keepdims=True) / m
            
            if l > 1:
                dA_prev = np.dot(self.parameters[f'W{l}'].T, dZ)
        
        return grads
    
    def update_parameters(self, grads):
        for l in range(1, self.L + 1):
            self.parameters[f'W{l}'] -= self.learning_rate * grads[f'dW{l}']
            self.parameters[f'b{l}'] -= self.learning_rate * grads[f'db{l}']
    
    def predict(self, X): 
        AL, _ = self.forward_propagation(X, training=False)
        predictions = np.argmax(AL, axis=0)
        return predictions
    
    def accuracy(self, X, Y):
        predictions = self.predict(X)
        true_labels = np.argmax(Y, axis=0)
        return np.mean(predictions == true_labels)