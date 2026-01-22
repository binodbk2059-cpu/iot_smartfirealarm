import pandas as pd
from sklearn.model_selection import train_test_split
from sklearn.linear_model import LinearRegression
from sklearn.metrics import mean_squared_error
import joblib

# 1. Load Data
# Save your generated data into a file named 'fire_risk_data.csv'
df = pd.read_csv('data.csv')

# 2. Prepare Features (X) and Target (y)
X = df[['temp', 'humidity', 'gas']]
y = df['risk']

# 3. Split Data
X_train, X_test, y_train, y_test = train_test_split(X, y, test_size=0.2, random_state=42)

# 4. Train Model
model = LinearRegression()
model.fit(X_train, y_train)

# 5. Evaluate
predictions = model.predict(X_test)
mse = mean_squared_error(y_test, predictions)
print(f"Mean Squared Error: {mse}")

# 6. Get Coefficients for Arduino
print("\n--- ARDUINO COEFFICIENTS ---")
print(f"Weight Temp (w2): {model.coef_[0]:.4f}")
print(f"Weight Humidity (w4): {model.coef_[1]:.4f}")
print(f"Weight Gas (w1): {model.coef_[2]:.4f}")
print(f"Intercept/Bias: {model.intercept_:.4f}")
print("----------------------------")

# 7. Save Model (Optional)
joblib.dump(model, 'fire_risk_model.pkl')