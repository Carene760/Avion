#pragma once

// Base class for all pages — like an abstract JPanel.
// Any page MUST implement render().
class Page {
public:
    virtual void render() = 0;  // Pure virtual = must be overridden
    virtual ~Page() = default;
};