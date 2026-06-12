from load_data import load_mnist_data, preprocess_data, one_hot_encode
from NN import DeepNeuralNetwork
from train import train_model

def main():
    
    print("Loading MNIST data...")
    X_train, y_train, X_test, y_test = load_mnist_data('mnist_train.csv', 'mnist_test.csv')
    
    X_train, X_test = preprocess_data(X_train, X_test)
    
    Y_train = one_hot_encode(y_train).T
    Y_test = one_hot_encode(y_test).T
    
    X_train = X_train.T
    X_test = X_test.T
    
    split_ratio = 0.8
    split_index = int(X_train.shape[1] * split_ratio)
    
    X_train_split = X_train[:, :split_index]
    Y_train_split = Y_train[:, :split_index]
    X_val = X_train[:, split_index:]
    Y_val = Y_train[:, split_index:]
    
    print(f"Training set: {X_train_split.shape[1]} samples")
    print(f"Validation set: {X_val.shape[1]} samples")
    print(f"Test set: {X_test.shape[1]} samples")
    
    layer_dims = [784, 512, 256, 128, 64, 32, 10]  
    
    print("Training the model...")
    model, costs, train_acc, val_acc = train_model(
        X_train_split, Y_train_split, X_val, Y_val,
        layer_dims=layer_dims,
        epochs=100,
        batch_size=128,
        learning_rate=0.1
    )
    
    test_accuracy = model.accuracy(X_test, Y_test)
    print(f"\nFinal Test Accuracy: {test_accuracy:.4f}")
    
    plt.figure(figsize=(12, 4))
    
    plt.subplot(1, 2, 1)
    plt.plot(costs)
    plt.title('Training Cost')
    plt.xlabel('Epoch')
    plt.ylabel('Cost')
    
    plt.subplot(1, 2, 2)
    plt.plot(train_acc, label='Training Accuracy')
    plt.plot(val_acc, label='Validation Accuracy')
    plt.title('Accuracy')
    plt.xlabel('Epoch')
    plt.ylabel('Accuracy')
    plt.legend()
    
    plt.tight_layout()
    plt.show()
    
    return model

if __name__ == "__main__":
    model = main()