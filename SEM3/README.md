# Semester 3 Projects

This folder contains three machine-learning notebooks, the movie-recommendation data archive, and the Sand-Tetris game project.

## Projects

- [`house_rent_prediction_colab.ipynb`](house_rent_prediction_colab.ipynb) — explores a house-rent dataset and compares Linear Regression with Random Forest regression. It loads data from Kaggle when available, with a CSV upload fallback, evaluates the models, and saves the selected model.
- [`mnist_cnn_lab.ipynb`](mnist_cnn_lab.ipynb) — trains a TensorFlow/Keras convolutional neural network on MNIST to classify handwritten digits. It evaluates accuracy, displays predictions and a confusion matrix, and saves the model.
- [`movie_recommendation_tmdb.ipynb`](movie_recommendation_tmdb.ipynb) — combines TMDB movie descriptions, genres, keywords, cast, and directors to recommend similar movies using CountVectorizer and cosine similarity.
- [`archive (1).zip`](archive%20(1).zip) — contains `tmdb_5000_movies.csv` and `tmdb_5000_credits.csv`, the two datasets used by the movie recommender.
- [`sand_tetris/`](sand_tetris/) — SDL2 C game project. See its [README](sand_tetris/README.md) for project contents and build instructions.

## Running the notebooks

The notebooks are designed for Google Colab or a Python Jupyter environment. In Colab, open a notebook and run its cells in order.

- The house-rent notebook uses pandas, NumPy, Matplotlib, Seaborn, and scikit-learn; it installs `kagglehub` for the Kaggle data option. If Kaggle loading is unavailable, upload the house-rent CSV when prompted.
- The MNIST notebook uses TensorFlow/Keras, NumPy, Matplotlib, scikit-learn, and Seaborn. Keras downloads the MNIST dataset when needed.
- For the movie recommender, extract `archive (1).zip` and upload both CSV files (`tmdb_5000_movies.csv` and `tmdb_5000_credits.csv`) when the notebook requests them. It uses pandas, NumPy, Matplotlib, and scikit-learn.

The data archive is kept alongside the movie notebook so its source datasets are easy to find.