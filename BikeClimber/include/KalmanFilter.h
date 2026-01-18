#pragma once

/**
 * @class KalmanFilter
 * @brief A generic 1D Kalman Filter implementation
 * 
 * This class implements a one-dimensional Kalman filter for state estimation.
 * It can be used for filtering various types of measurements such as angles,
 * positions, velocities, etc.
 */
class KalmanFilter
{
public:
    /**
     * @brief Construct a new KalmanFilter object
     * 
     * @param initialState Initial state estimate
     * @param initialUncertainty Initial uncertainty estimate (covariance)
     * @param processNoise Process noise variance (Q)
     * @param measurementNoise Measurement noise variance (R)
     * @param timeStep Default time step between predictions (delta t)
     * @param autoTimeTracking Whether to automatically track time between updates
     */
    KalmanFilter(double initialState = 0.0,
                double initialUncertainty = 4.0,  // 2^2
                double processNoise = 4.0,        // 2^2
                double measurementNoise = 9.0,    // 3^2
                double timeStep = 0.010,         // 10ms default
                bool autoTimeTracking = true);    // Enable auto time tracking by default
    
    /**
     * @brief Update the Kalman filter with a new measurement
     * 
     * @param measurement The measured value
     * @param controlInput The control input (e.g., angular rate, velocity)
     * @return double The filtered state estimate
     */
    double update(double measurement, double controlInput = 0.0);
    
    /**
     * @brief Update the Kalman filter with a new measurement and explicit time step
     * 
     * @param measurement The measured value
     * @param controlInput The control input (e.g., angular rate, velocity)
     * @param timeStep Time step since last update (delta t) in seconds
     * @return double The filtered state estimate
     */
    double updateWithTimeStep(double measurement, double controlInput = 0.0, double timeStep = 0.0);
    
    /**
     * @brief Get the current state estimate
     * 
     * @return double Current state estimate
     */
    double getState() const;
    
    /**
     * @brief Get the current uncertainty (covariance)
     * 
     * @return double Current uncertainty
     */
    double getUncertainty() const;
    
    /**
     * @brief Set filter parameters
     * 
     * @param processNoise Process noise variance (Q)
     * @param measurementNoise Measurement noise variance (R)
     * @param timeStep Time step between predictions (delta t)
     */
    void setParameters(double processNoise, double measurementNoise, double timeStep);
    
    /**
     * @brief Reset the filter state
     * 
     * @param newState New state estimate
     * @param newUncertainty New uncertainty estimate
     */
    void reset(double newState, double newUncertainty);
    
private:
    double state_;           // Current state estimate
    double uncertainty_;     // Current uncertainty (covariance)
    double processNoise_;    // Process noise variance (Q)
    double measurementNoise_; // Measurement noise variance (R)
    double timeStep_;        // Default time step (delta t)
    unsigned long lastUpdateTime_; // Last update time in microseconds
    bool autoTimeTracking_;  // Whether to automatically track time between updates
};