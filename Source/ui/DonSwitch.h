// DonSwitch.h
// The "Don" switch of Don Schifuso's Room: a fedora above a toggle. Off, the
// hat sits flat and grey; on, it turns black with a brick-red band and a
// feather, tips its brim (a short animation) and three little strokes pop
// out. The whole thing is one button (alt-click = default, off).

#pragma once

#include "Components.h"

class DonSwitch : public ResetToggle, private juce::Timer
{
public:
    DonSwitch() : ResetToggle ("Don", false) {}

    void paintButton (juce::Graphics& g, bool over, bool) override
    {
        using namespace sketch;
        const bool on = getToggleState();
        const auto r = getLocalBounds().toFloat();
        const float cx = r.getCentreX();

        // ---- the hat ----
        const float k = 0.68f;
        const juce::Point<float> c (cx, 46.0f + 4.0f * (1.0f - tilt));
        juce::Path brim, crown, band, feather;
        brim.addEllipse (c.x - 44.0f * k, c.y - 6.0f * k, 88.0f * k, 18.0f * k);
        crown.startNewSubPath (c.x - 26.0f * k, c.y + 2.0f * k);
        crown.lineTo (c.x - 24.0f * k, c.y - 24.0f * k);
        crown.quadraticTo (c.x - 17.0f * k, c.y - 31.0f * k, c.x - 10.0f * k, c.y - 30.0f * k);
        crown.quadraticTo (c.x - 4.0f * k, c.y - 29.0f * k, c.x, c.y - 24.0f * k);   // the pinch
        crown.quadraticTo (c.x + 4.0f * k, c.y - 29.0f * k, c.x + 10.0f * k, c.y - 30.0f * k);
        crown.quadraticTo (c.x + 17.0f * k, c.y - 31.0f * k, c.x + 24.0f * k, c.y - 24.0f * k);
        crown.lineTo (c.x + 26.0f * k, c.y + 2.0f * k);
        crown.closeSubPath();
        band.addQuadrilateral (c.x - 25.5f * k, c.y - 7.0f * k, c.x + 25.5f * k, c.y - 7.0f * k,
                               c.x + 26.0f * k, c.y + 2.0f * k, c.x - 26.0f * k, c.y + 2.0f * k);
        feather.startNewSubPath (c.x + 14.0f * k, c.y - 5.0f * k);
        feather.quadraticTo (c.x + 24.0f * k, c.y - 14.0f * k, c.x + 28.0f * k, c.y - 25.0f * k);

        const auto tf = juce::AffineTransform::rotation (juce::degreesToRadians (13.0f) * tilt, c.x, c.y);
        brim.applyTransform (tf); crown.applyTransform (tf); band.applyTransform (tf); feather.applyTransform (tf);

        const auto felt = colour::ink.interpolatedWith (juce::Colour (0xFFC9BDAF), 1.0f - tilt);
        const auto ribbon = juce::Colour (0xFFA89C8E).interpolatedWith (colour::accent, tilt);
        g.setColour (felt);   g.fillPath (brim);
        g.setColour (colour::ink); g.strokePath (brim, juce::PathStrokeType (1.8f));
        g.setColour (felt);   g.fillPath (crown);
        g.setColour (ribbon); g.fillPath (band);
        g.setColour (colour::ink); g.strokePath (crown, juce::PathStrokeType (1.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        if (tilt > 0.05f)
            stroke (g, feather, 2.0f, colour::knob.withAlpha (tilt));

        // "ta-da" strokes
        if (tilt > 0.5f)
            for (int i = 0; i < 3; ++i)
            {
                const float a = juce::degreesToRadians (-70.0f + 25.0f * (float) i);
                const juce::Point<float> o (cx + 6.0f, 32.0f);
                const float r0 = 30.0f, r1 = 30.0f + 7.0f * (tilt - 0.5f) * 2.0f;
                stroke (g, line ({ o.x + r0 * std::cos (a), o.y + r0 * std::sin (a) }, { o.x + r1 * std::cos (a), o.y + r1 * std::sin (a) }, 900u + (uint32_t) i, 0.2f),
                        2.0f, colour::accent);
            }

        // ---- the toggle ----
        const auto tr = juce::Rectangle<float> (48.0f, 24.0f).withCentre ({ cx, 98.0f });
        g.setColour (on ? colour::accent : colour::knob);
        g.fillRoundedRectangle (tr, 12.0f);
        g.setColour (colour::ink);
        g.drawRoundedRectangle (tr, 12.0f, over ? 2.2f : 1.8f);
        const float kx = tr.getX() + 12.0f + (tr.getWidth() - 24.0f) * tilt;
        const auto knobR = juce::Rectangle<float> (16.0f, 16.0f).withCentre ({ kx, tr.getCentreY() });
        g.setColour (on ? colour::knob : colour::ink);
        g.fillEllipse (knobR);
        g.setColour (colour::ink);
        g.drawEllipse (knobR, 1.4f);

        g.setFont (fonts->hand (14.0f));
        g.setColour (on ? colour::accent : colour::soft);
        g.drawText (on ? "on" : "off", juce::Rectangle<float> (r.getX(), 114.0f, r.getWidth(), 18.0f), juce::Justification::centred, false);
        g.setFont (fonts->hand (13.0f));
        g.setColour (colour::soft);
        g.drawFittedText (on ? "the room\nas recorded" : "Time shapes\nthe room",
                          juce::Rectangle<int> (0, 150, getWidth(), 40), juce::Justification::centredTop, 2);
    }

    void buttonStateChanged() override { startTimerHz (60); ResetToggle::buttonStateChanged(); }
    void clicked (const juce::ModifierKeys& m) override { ResetToggle::clicked (m); startTimerHz (60); }

    // so a host or a preset that flips the switch also moves the hat
    void syncHat() { if (std::abs (tilt - target()) > 0.001f) startTimerHz (60); }
    // no animation (when the window opens)
    void snapHat() { tilt = target(); repaint(); }

private:
    float target() const { return getToggleState() ? 1.0f : 0.0f; }

    void timerCallback() override
    {
        const float t = target();
        tilt += (t - tilt) * 0.28f;
        if (std::abs (t - tilt) < 0.01f) { tilt = t; stopTimer(); }
        repaint();
    }

    float tilt = 0.0f;   // 0 = flat (off) .. 1 = tipped (on)
};
