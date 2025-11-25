#include <gtest/gtest.h>
#include "../include/App.h"
#include <thread>
#include <chrono>

// Simple test to verify App instantiation
TEST(AppTest, Initialization) {
    App app;
    // Just check if we can get the underlying app
    EXPECT_NO_THROW(app.get_app());
}

// More complex tests would require mocking or running the server in a separate thread
// and making HTTP requests to it.
