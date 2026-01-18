#include "KalmanFilter.h"
#include <Arduino.h>

KalmanFilter::KalmanFilter(double initialState, 
                          double initialUncertainty, 
                          double processNoise, 
                          double measurementNoise, 
                          double timeStep,
                          bool autoTimeTracking)
    : state_(initialState),
      uncertainty_(initialUncertainty),
      processNoise_(processNoise),
      measurementNoise_(measurementNoise),
      timeStep_(timeStep),
      lastUpdateTime_(0),
      autoTimeTracking_(autoTimeTracking)
{
}

double KalmanFilter::update(double measurement, double controlInput)
{
    // Calculate time step if auto tracking is enabled
    double dt = timeStep_;
    
    if (autoTimeTracking_ && lastUpdateTime_ > 0) {
        unsigned long currentTime = micros();
        unsigned long elapsedMicros = currentTime - lastUpdateTime_;
        dt = static_cast<double>(elapsedMicros) / 1000000.0; // Convert microseconds to seconds
        lastUpdateTime_ = currentTime;
    }
    
    // Prediction step
    // Predict state: x = x + dt * u (where u is control input/derivative)
    state_ = state_ + dt * controlInput;
    
    // Predict uncertainty: P = P + dt^2 * Q
    uncertainty_ = uncertainty_ + dt * dt * processNoise_;
    
    // Update step
    // Calculate Kalman gain: K = P / (P + R)
    double kalmanGain = uncertainty_ / (uncertainty_ + measurementNoise_);
    
    // Update state with measurement: x = x + K * (z - x)
    state_ = state_ + kalmanGain * (measurement - state_);
    
    // Update uncertainty: P = (1 - K) * P
    uncertainty_ = (1 - kalmanGain) * uncertainty_;
    
    // Update last update time if this is the first call
    if (autoTimeTracking_ && lastUpdateTime_ == 0) {
        lastUpdateTime_ = micros();
    }
    
    return state_;
}

double KalmanFilter::updateWithTimeStep(double measurement, double controlInput, double timeStep)
{
    // Use the provided time step, or fall back to the default if not provided
    double dt = (timeStep > 0.0) ? timeStep : timeStep_;
    
    // Prediction step
    // Predict state: x = x + dt * u (where u is control input/derivative)
    state_ = state_ + dt * controlInput;
    
    // Predict uncertainty: P = P + dt^2 * Q
    uncertainty_ = uncertainty_ + dt * dt * processNoise_;
    
    // Update step
    // Calculate Kalman gain: K = P / (P + R)
    double kalmanGain = uncertainty_ / (uncertainty_ + measurementNoise_);
    
    // Update state with measurement: x = x + K * (z - x)
    state_ = state_ + kalmanGain * (measurement - state_);
    
    // Update uncertainty: P = (1 - K) * P
    uncertainty_ = (1 - kalmanGain) * uncertainty_;
    
    return state_;
}

double KalmanFilter::getState() const
{
    return state_;
}

double KalmanFilter::getUncertainty() const
{
    return uncertainty_;
}

void KalmanFilter::setParameters(double processNoise, double measurementNoise, double timeStep)
{
    processNoise_ = processNoise;
    measurementNoise_ = measurementNoise;
    timeStep_ = timeStep;
}

void KalmanFilter::reset(double newState, double newUncertainty)
{
    state_ = newState;
    uncertainty_ = newUncertainty;
}