import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
from NN import DeepNeuralNetwork

def train_model(X_train, Y_train, X_val, Y_val, layer_dims, epochs=100, batch_size=128, learning_rate=0.1):
    model = DeepNeuralNetwork(layer_dims, learning_rate=learning_rate)
    
    m = X_train.shape[1]
    costs = []
    train_accuracies = []
    val_accuracies = []
    
    for epoch in range(epochs):
        permutation = np.random.permutation(m)
        X_shuffled = X_train[:, permutation]
        Y_shuffled = Y_train[:, permutation]
        
        epoch_cost = 0
        num_batches = m // batch_size
        
        for i in range(0, m, batch_size):
            X_batch = X_shuffled[:, i:i+batch_size]
            Y_batch = Y_shuffled[:, i:i+batch_size]
            
            AL, cache = model.forward_propagation(X_batch)
            
            batch_cost = model.compute_cost(AL, Y_batch)
            epoch_cost += batch_cost
        
            grads = model.backward_propagation(X_batch, Y_batch, cache)
            model.update_parameters(grads)
        
        avg_cost = epoch_cost / num_batches
        costs.append(avg_cost)
        
        train_acc = model.accuracy(X_train, Y_train)
        val_acc = model.accuracy(X_val, Y_val)
        
        train_accuracies.append(train_acc)
        val_accuracies.append(val_acc)
        
        if epoch % 10 == 0:
            print(f"Epoch {epoch}: Cost = {avg_cost:.4f}, Train Acc = {train_acc:.4f}, Val Acc = {val_acc:.4f}")
    
    return model, costs, train_accuracies, val_accuracies