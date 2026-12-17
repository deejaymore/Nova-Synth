#include "PluginEditor.h"
#include "Presets.h"

using namespace juce;

//============================================================================== LookAndFeel
NovaLookAndFeel::NovaLookAndFeel()
{
    setColour (ResizableWindow::backgroundColourId, NovaColours::bg);
    setColour (Label::textColourId, NovaColours::text);
    setColour (Slider::textBoxTextColourId, NovaColours::text);
    setColour (Slider::textBoxOutlineColourId, Colours::transparentBlack);
    setColour (Slider::textBoxBackgroundColourId, Colours::transparentBlack);
    setColour (ComboBox::backgroundColourId, NovaColours::panelHi);
    setColour (ComboBox::outlineColourId, NovaColours::panelHi.brighter (0.15f));
    setColour (ComboBox::textColourId, NovaColours::text);
    setColour (ComboBox::arrowColourId, NovaColours::accent);
    setColour (PopupMenu::backgroundColourId, NovaColours::panel);
    setColour (PopupMenu::highlightedBackgroundColourId, NovaColours::accent.withAlpha (0.3f));
    setColour (TextButton::buttonColourId, NovaColours::panelHi);
    setColour (TextButton::textColourOffId, NovaColours::text);
    setColour (ToggleButton::tickColourId, NovaColours::accent);
    setColour (ToggleButton::tickDisabledColourId, NovaColours::textDim);
    setColour (ListBox::backgroundColourId, NovaColours::panel);
    setColour (TabbedComponent::backgroundColourId, NovaColours::bg);
    setColour (TabbedComponent::outlineColourId, Colours::transparentBlack);
    setColour (TabbedButtonBar::tabOutlineColourId, Colours::transparentBlack);
    setColour (TabbedButtonBar::frontOutlineColourId, Colours::transparentBlack);
    setColour (TabbedButtonBar::tabTextColourId, NovaColours::textDim);
    setColour (TabbedButtonBar::frontTextColourId, NovaColours::accent);
}

void NovaLookAndFeel::drawRotarySlider (Graphics& g, int x, int y, int w, int h, float pos,
                                        float startAngle, float endAngle, Slider&)
{
    auto bounds = Rectangle<int> (x, y, w, h).toFloat().reduced (4.0f);
    const float radius = jmin (bounds.getWidth(), bounds.getHeight()) * 0.5f;
    const auto centre = bounds.getCentre();
    const float lineW = 3.5f;
    const float arcR = radius - lineW;
    const float angle = startAngle + pos * (endAngle - startAngle);

    g.setColour (NovaColours::panelHi.darker (0.3f));
    g.fillEllipse (Rectangle<float> (arcR * 2.0f - 6.0f, arcR * 2.0f - 6.0f).withCentre (centre));

    Path track;
    track.addCentredArc (centre.x, centre.y, arcR, arcR, 0.0f, startAngle, endAngle, true);
    g.setColour (NovaColours::panelHi.brighter (0.1f));
    g.strokePath (track, PathStrokeType (lineW, PathStrokeType::curved, PathStrokeType::rounded));

    Path value;
    value.addCentredArc (centre.x, centre.y, arcR, arcR, 0.0f, startAngle, angle, true);
    g.setGradientFill (ColourGradient (NovaColours::accent, bounds.getBottomLeft(),
                                       NovaColours::accent2, bounds.getTopRight(), false));
    g.strokePath (value, PathStrokeType (lineW, PathStrokeType::curved, PathStrokeType::rounded));

    const Point<float> tip (centre.x + (arcR - 9.0f) * std::sin (angle),
                            centre.y - (arcR - 9.0f) * std::cos (angle));
    g.setColour (NovaColours::text);
    g.drawLine (Line<float> (centre.getPointOnCircumference (arcR * 0.25f, angle), tip), 2.0f);
}

//============================================================================== ParamControl
ParamControl::ParamControl (AudioProcessorValueTreeState& state, const String& paramId, const String& caption)
{
    label.setText (caption, dontSendNotification);
    label.setJustificationType (Justification::centred);
    label.setFont (FontOptions (12.0f, Font::bold));
    label.setColour (Label::textColourId, NovaColours::textDim);
    addAndMakeVisible (label);

    auto* param = state.getParameter (paramId);
    jassert (param != nullptr);

    if (auto* choice = dynamic_cast<AudioParameterChoice*> (param))
    {
        combo = std::make_unique<ComboBox>();
        combo->addItemList (choice->choices, 1);
        addAndMakeVisible (*combo);
        comboAtt = std::make_unique<AudioProcessorValueTreeState::ComboBoxAttachment> (state, paramId, *combo);
    }
    else if (dynamic_cast<AudioParameterBool*> (param) != nullptr)
    {
        toggle = std::make_unique<ToggleButton> ("");
        addAndMakeVisible (*toggle);
        toggleAtt = std::make_unique<AudioProcessorValueTreeState::ButtonAttachment> (state, paramId, *toggle);
    }
    else
    {
        slider = std::make_unique<Slider> (Slider::RotaryHorizontalVerticalDrag, Slider::TextBoxBelow);
        slider->setTextBoxStyle (Slider::TextBoxBelow, false, 76, 16);
        slider->setDoubleClickReturnValue (true, (double) param->convertFrom0to1 (param->getDefaultValue()));
        addAndMakeVisible (*slider);
        sliderAtt = std::make_unique<AudioProcessorValueTreeState::SliderAttachment> (state, paramId, *slider);
    }
}

void ParamControl::resized()
{
    auto r = getLocalBounds();
    label.setBounds (r.removeFromTop (16));

    if (slider != nullptr)
        slider->setBounds (r);
    else if (combo != nullptr)
        combo->setBounds (r.withSizeKeepingCentre (r.getWidth() - 4, 24));
    else if (toggle != nullptr)
        toggle->setBounds (r.withSizeKeepingCentre (28, 28));
}


//============================================================================== SampleSelector
SampleSelector::SampleSelector (NovaAudioProcessor& p) : proc (p)
{
    label.setText ("Instrumento", dontSendNotification);
    label.setJustificationType (Justification::centred);
    label.setFont (FontOptions (12.0f, Font::bold));
    label.setColour (Label::textColourId, NovaColours::textDim);
    addAndMakeVisible (label);

    box.onChange = [this]
    {
        const int id = box.getSelectedId();
        if (id <= 1)
        {
            proc.setSampleInstrument ({});
            return;
        }
        const auto& e = entries[(size_t) (id - 2)];
        proc.setSampleInstrument (e.id);
        if (auto* on = proc.apvts.getParameter ("s_on"))
            if (on->getValue() < 0.5f)
                on->setValueNotifyingHost (1.0f);
    };
    addAndMakeVisible (box);

    refreshItems();
    startTimerHz (4);
}

void SampleSelector::refreshItems()
{
    proc.getLibrary().rescan();
    entries = proc.getLibrary().getEntries();

    box.clear (dontSendNotification);
    box.addItem ("(sin sample)", 1);
    String lastCat;
    for (size_t i = 0; i < entries.size(); ++i)
    {
        if (entries[i].category != lastCat)
        {
            box.addSectionHeading (entries[i].category);
            lastCat = entries[i].category;
        }
        box.addItem (entries[i].name, (int) i + 2);
    }
    if (entries.empty())
        box.setTextWhenNothingSelected ("No hay samples");
    timerCallback();
}

void SampleSelector::timerCallback()
{
    const auto current = proc.getSampleInstrument();
    int id = 1;
    for (size_t i = 0; i < entries.size(); ++i)
        if (entries[i].id == current) id = (int) i + 2;
    if (box.getSelectedId() != id)
        box.setSelectedId (id, dontSendNotification);
}

void SampleSelector::resized()
{
    auto r = getLocalBounds();
    label.setBounds (r.removeFromTop (16));
    box.setBounds (r.withSizeKeepingCentre (r.getWidth() - 4, 26));
}

//============================================================================== Section / Page
Section::Section (NovaAudioProcessor& p, const SectionSpec& spec)
    : title (spec.title), cellWidth (spec.cellWidth), height (spec.height)
{
    for (auto& [id, caption] : spec.controls)
    {
        Component* c = id == "#sample" ? static_cast<Component*> (new SampleSelector (p))
                                       : static_cast<Component*> (new ParamControl (p.apvts, id, caption));
        addAndMakeVisible (controls.add (c));
    }
}

void Section::paint (Graphics& g)
{
    auto r = getLocalBounds().toFloat();
    g.setColour (NovaColours::panel);
    g.fillRoundedRectangle (r, 8.0f);
    g.setColour (NovaColours::accent);
    g.setFont (FontOptions (13.0f, Font::bold));
    g.drawText (title, getLocalBounds().reduced (12, 0).removeFromTop (24), Justification::centredLeft);
}

void Section::resized()
{
    auto r = getLocalBounds().reduced (8, 4);
    r.removeFromTop (20);
    for (auto* c : controls)
    {
        const int w = dynamic_cast<SampleSelector*> (c) != nullptr ? 190 : cellWidth;
        c->setBounds (r.removeFromLeft (w).reduced (2, 0));
    }
}

Page::Page (NovaAudioProcessor& p, const std::vector<SectionSpec>& specs)
{
    for (auto& s : specs)
        addAndMakeVisible (sections.add (new Section (p, s)));
}

void Page::resized()
{
    auto r = getLocalBounds().reduced (8);
    for (auto* s : sections)
    {
        s->setBounds (r.removeFromTop (s->getPreferredHeight()));
        r.removeFromTop (8);
    }
}

//============================================================================== Editor
static std::vector<SectionSpec> oscSpecs()
{
    std::vector<SectionSpec> specs;
    for (auto pre : { "a_", "b_" })
    {
        const String p (pre);
        specs.push_back ({ p == "a_" ? "OSC A" : "OSC B",
                           { { p + "on", "On" }, { p + "wave", "Wave" }, { p + "oct", "Octave" }, { p + "semi", "Semi" },
                             { p + "unison", "Unison" }, { p + "detune", "Detune" }, { p + "level", "Level" }, { p + "pan", "Pan" } } });
    }
    specs.push_back ({ "SAMPLE",
                       { { "#sample", "" }, { "s_on", "On" }, { "s_oct", "Octave" }, { "s_semi", "Semi" },
                         { "s_level", "Level" }, { "s_pan", "Pan" }, { "s_start", "Start" } } });
    return specs;
}

NovaAudioProcessorEditor::NovaAudioProcessorEditor (NovaAudioProcessor& p)
    : AudioProcessorEditor (&p), proc (p),
      keyboard (p.keyboardState, MidiKeyboardComponent::horizontalKeyboard)
{
    setLookAndFeel (&lnf);

    presetName.setFont (FontOptions (24.0f, Font::bold));
    presetName.setJustificationType (Justification::centred);
    presetName.setColour (Label::textColourId, NovaColours::text);
    addAndMakeVisible (presetName);

    presetCategory.setFont (FontOptions (12.0f));
    presetCategory.setJustificationType (Justification::centred);
    presetCategory.setColour (Label::textColourId, NovaColours::accent);
    addAndMakeVisible (presetCategory);

    prevButton.onClick = [this] { stepPreset (-1); };
    nextButton.onClick = [this] { stepPreset (+1); };
    addAndMakeVisible (prevButton);
    addAndMakeVisible (nextButton);

    saveButton.onClick = [this] { showSaveDialog(); };
    deleteButton.onClick = [this] { confirmDelete(); };
    addAndMakeVisible (saveButton);
    addAndMakeVisible (deleteButton);

    styleBox.addItem ("Todos los estilos", 1);
    styleBox.addItemList (getPresetStyles(), 2);
    styleBox.setSelectedId (1, dontSendNotification);
    styleBox.onChange = [this] { rebuildFilter(); };
    addAndMakeVisible (styleBox);

    categoryBox.onChange = [this] { rebuildFilter(); };
    addAndMakeVisible (categoryBox);
    refreshCategories();

    presetList.setRowHeight (24);
    presetList.setColour (ListBox::outlineColourId, Colours::transparentBlack);
    addAndMakeVisible (presetList);

    const auto tabColour = NovaColours::bg;

    tabs.setTabBarDepth (30);
    tabs.addTab ("MAIN", tabColour, new Page (p, {
        { "MACROS", { { "m_bright", "BRILLO" }, { "m_move", "MOVIMIENTO" }, { "m_space", "ESPACIO" }, { "m_pump", "BOMBEO" } }, 150, 150 },
        { "SONIDO", { { "f_cutoff", "Cutoff" }, { "f_reso", "Resonance" }, { "amp_a", "Attack" }, { "amp_r", "Release" },
                      { "cho_mix", "Chorus" }, { "dly_mix", "Delay" }, { "rev_mix", "Reverb" }, { "master", "Volume" } } },
        { "ARP", { { "arp_on", "On" }, { "arp_mode", "Mode" }, { "arp_rate", "Rate" }, { "arp_oct", "Octaves" }, { "arp_gate", "Gate" } } },
    }), true);
    tabs.addTab ("OSC", tabColour, new Page (p, oscSpecs()), true);
    tabs.addTab ("FILTER", tabColour, new Page (p, {
        { "FILTER", { { "f_type", "Type" }, { "f_cutoff", "Cutoff" }, { "f_reso", "Resonance" }, { "f_envamt", "Env Amt" }, { "f_key", "Key Track" } } },
        { "FILTER ENVELOPE", { { "fe_a", "Attack" }, { "fe_d", "Decay" }, { "fe_s", "Sustain" }, { "fe_r", "Release" } } },
        { "AMP ENVELOPE", { { "amp_a", "Attack" }, { "amp_d", "Decay" }, { "amp_s", "Sustain" }, { "amp_r", "Release" } } },
    }), true);
    tabs.addTab ("MOD", tabColour, new Page (p, {
        { "LFO", { { "lfo_dest", "Target" }, { "lfo_rate", "Rate" }, { "lfo_amt", "Amount" } } },
        { "ARPEGGIATOR", { { "arp_on", "On" }, { "arp_mode", "Mode" }, { "arp_rate", "Rate" }, { "arp_oct", "Octaves" }, { "arp_gate", "Gate" } } },
    }), true);
    tabs.addTab ("FX", tabColour, new Page (p, {
        { "CHORUS / DELAY", { { "cho_mix", "Chorus" }, { "cho_rate", "Ch. Rate" }, { "dly_mix", "Delay" }, { "dly_time", "Time" }, { "dly_fb", "Feedback" } } },
        { "REVERB / OUTPUT", { { "rev_mix", "Reverb" }, { "rev_size", "Size" }, { "master", "Volume" } } },
    }), true);
    addAndMakeVisible (tabs);

    keyboard.setLowestVisibleKey (36);
    keyboard.setKeyWidth (22.0f);
    keyboard.setColour (MidiKeyboardComponent::keyDownOverlayColourId, NovaColours::accent.withAlpha (0.7f));
    keyboard.setColour (MidiKeyboardComponent::mouseOverKeyOverlayColourId, NovaColours::accent.withAlpha (0.25f));
    addAndMakeVisible (keyboard);

    rebuildFilter();
    setSize (1000, 610);
    startTimerHz (15);
}

NovaAudioProcessorEditor::~NovaAudioProcessorEditor()
{
    stopTimer();
    if (saveDialog != nullptr)
        saveDialog->exitModalState (0);
    saveDialog.reset();
    setLookAndFeel (nullptr);
}

void NovaAudioProcessorEditor::paint (Graphics& g)
{
    g.fillAll (NovaColours::bg);

    auto header = getLocalBounds().removeFromTop (64);
    g.setGradientFill (ColourGradient (NovaColours::panel, 0.0f, 0.0f, NovaColours::bg, 0.0f, 64.0f, false));
    g.fillRect (header);

    g.setFont (FontOptions (28.0f, Font::bold));
    g.setGradientFill (ColourGradient (NovaColours::accent, 20.0f, 0.0f, NovaColours::accent2, 160.0f, 0.0f, false));
    g.drawText ("NOVA", header.withTrimmedLeft (20).withWidth (140), Justification::centredLeft);

    g.setColour (NovaColours::textDim);
    g.setFont (FontOptions (11.0f));
    g.drawText ("SYNTH", header.withTrimmedLeft (105).withWidth (80), Justification::centredLeft);

    auto display = header.withSizeKeepingCentre (420, 48);
    g.setColour (NovaColours::panelHi.darker (0.4f));
    g.fillRoundedRectangle (display.toFloat(), 8.0f);
    g.setColour (NovaColours::accent.withAlpha (0.35f));
    g.drawRoundedRectangle (display.toFloat().reduced (0.5f), 8.0f, 1.0f);
}

void NovaAudioProcessorEditor::resized()
{
    auto r = getLocalBounds();
    auto header = r.removeFromTop (64);

    auto display = header.withSizeKeepingCentre (420, 48);
    prevButton.setBounds (display.getX() - 40, display.getCentreY() - 15, 32, 30);
    nextButton.setBounds (display.getRight() + 8, display.getCentreY() - 15, 32, 30);
    auto d = display.reduced (8, 2);
    presetCategory.setBounds (d.removeFromTop (14));
    presetName.setBounds (d);

    keyboard.setBounds (r.removeFromBottom (80).reduced (8, 4));

    auto left = r.removeFromLeft (220).reduced (8);
    styleBox.setBounds (left.removeFromTop (26));
    left.removeFromTop (6);
    categoryBox.setBounds (left.removeFromTop (26));
    left.removeFromTop (6);
    auto buttons = left.removeFromBottom (28);
    saveButton.setBounds (buttons.removeFromLeft (buttons.getWidth() / 2).reduced (0, 0).withTrimmedRight (3));
    deleteButton.setBounds (buttons.withTrimmedLeft (3));
    left.removeFromBottom (6);
    presetList.setBounds (left);

    tabs.setBounds (r.reduced (0, 4));
}

//============================================================================== Preset browsing
void NovaAudioProcessorEditor::refreshCategories()
{
    const auto selected = categoryBox.getText();
    StringArray cats;
    for (auto& e : proc.getPresetList())
        cats.addIfNotAlreadyThere (e.category);

    categoryBox.clear (dontSendNotification);
    categoryBox.addItem ("Todas las categorias", 1);
    categoryBox.addItemList (cats, 2);
    const int idx = cats.indexOf (selected);
    categoryBox.setSelectedId (idx >= 0 ? idx + 2 : 1, dontSendNotification);
}

void NovaAudioProcessorEditor::rebuildFilter()
{
    const auto& presets = proc.getPresetList();
    const String cat = categoryBox.getSelectedId() <= 1 ? String() : categoryBox.getText();
    const String style = styleBox.getSelectedId() <= 1 ? String() : styleBox.getText();

    filtered.clear();
    for (int i = 0; i < (int) presets.size(); ++i)
    {
        const auto& e = presets[(size_t) i];
        if ((cat.isEmpty() || e.category == cat) && (style.isEmpty() || e.style == style))
            filtered.push_back (i);
    }

    presetList.updateContent();
    shownPreset = -1;
    syncToProcessor();
    presetList.repaint();
}

void NovaAudioProcessorEditor::syncToProcessor()
{
    const int current = proc.getCurrentProgram();
    if (current == shownPreset)
        return;

    shownPreset = current;
    const auto& presets = proc.getPresetList();
    if (isPositiveAndBelow (current, (int) presets.size()))
    {
        const auto& e = presets[(size_t) current];
        presetName.setText (e.name, dontSendNotification);
        presetCategory.setText ((e.isUser ? "USER  ·  " : String()) + e.category.toUpperCase()
                                    + "  ·  " + e.style.toUpperCase(), dontSendNotification);
        deleteButton.setEnabled (e.isUser);
    }

    const ScopedValueSetter<bool> svs (updatingList, true);
    const auto it = std::find (filtered.begin(), filtered.end(), current);
    if (it != filtered.end())
    {
        const int row = (int) std::distance (filtered.begin(), it);
        presetList.selectRow (row);
    }
    else
    {
        presetList.deselectAllRows();
    }
}

void NovaAudioProcessorEditor::stepPreset (int delta)
{
    if (filtered.empty())
        return;

    const int current = proc.getCurrentProgram();
    auto it = std::find (filtered.begin(), filtered.end(), current);
    int row = it == filtered.end() ? 0 : (int) std::distance (filtered.begin(), it) + delta;
    const int n = (int) filtered.size();
    row = ((row % n) + n) % n;

    proc.setCurrentProgram (filtered[(size_t) row]);
    syncToProcessor();
}

void NovaAudioProcessorEditor::showSaveDialog()
{
    const auto& presets = proc.getPresetList();
    const int current = proc.getCurrentProgram();
    String name, category = "User", style = "General";
    if (isPositiveAndBelow (current, (int) presets.size()))
    {
        const auto& e = presets[(size_t) current];
        name = e.isUser ? e.name : e.name + " (mio)";
        category = e.category;
        style = e.style;
    }

    StringArray cats;
    for (auto& e : presets)
        cats.addIfNotAlreadyThere (e.category);
    cats.addIfNotAlreadyThere ("User");
    const auto styles = getPresetStyles();

    saveDialog = std::make_unique<AlertWindow> ("Guardar preset", "Se guarda en Documentos\\Nova Synth\\Presets",
                                                MessageBoxIconType::NoIcon, this);
    saveDialog->addTextEditor ("name", name, "Nombre");
    saveDialog->addComboBox ("category", cats, "Categoria");
    saveDialog->addComboBox ("style", styles, "Estilo");
    saveDialog->getComboBoxComponent ("category")->setSelectedItemIndex (jmax (0, cats.indexOf (category)), dontSendNotification);
    saveDialog->getComboBoxComponent ("style")->setSelectedItemIndex (jmax (0, styles.indexOf (style)), dontSendNotification);
    saveDialog->addButton ("Guardar", 1, KeyPress (KeyPress::returnKey));
    saveDialog->addButton ("Cancelar", 0, KeyPress (KeyPress::escapeKey));

    saveDialog->enterModalState (true, ModalCallbackFunction::create ([this] (int result)
    {
        if (saveDialog == nullptr)
            return;
        saveDialog->setVisible (false);
        if (result != 1)
            return;

        const auto newName = saveDialog->getTextEditorContents ("name").trim();
        const auto cat = saveDialog->getComboBoxComponent ("category")->getText();
        const auto sty = saveDialog->getComboBoxComponent ("style")->getText();
        if (newName.isEmpty())
            return;

        if (proc.saveUserPreset (newName, cat, sty))
        {
            refreshCategories();
            rebuildFilter();
        }
        else
        {
            AlertWindow::showAsync (MessageBoxOptions().withIconType (MessageBoxIconType::WarningIcon)
                                        .withTitle ("No se pudo guardar").withMessage ("Revisa el nombre del preset.")
                                        .withButton ("OK").withAssociatedComponent (this), nullptr);
        }
    }), false);
}

void NovaAudioProcessorEditor::confirmDelete()
{
    const int current = proc.getCurrentProgram();
    const auto& presets = proc.getPresetList();
    if (! isPositiveAndBelow (current, (int) presets.size()) || ! presets[(size_t) current].isUser)
        return;

    const auto name = presets[(size_t) current].name;
    SafePointer<NovaAudioProcessorEditor> safe (this);
    AlertWindow::showAsync (MessageBoxOptions().withIconType (MessageBoxIconType::QuestionIcon)
                                .withTitle ("Borrar preset").withMessage ("Borrar \"" + name + "\"? No se puede deshacer.")
                                .withButton ("Borrar").withButton ("Cancelar").withAssociatedComponent (this),
                            [safe, current] (int result)
                            {
                                if (safe == nullptr || result != 1)
                                    return;
                                safe->proc.deleteUserPreset (current);
                                safe->refreshCategories();
                                safe->rebuildFilter();
                            });
}

void NovaAudioProcessorEditor::timerCallback()
{
    syncToProcessor();
}

int NovaAudioProcessorEditor::getNumRows()
{
    return (int) filtered.size();
}

void NovaAudioProcessorEditor::paintListBoxItem (int row, Graphics& g, int width, int height, bool selected)
{
    if (! isPositiveAndBelow (row, (int) filtered.size()))
        return;

    const auto& preset = proc.getPresetList()[(size_t) filtered[(size_t) row]];

    if (selected)
    {
        g.setColour (NovaColours::accent.withAlpha (0.18f));
        g.fillRect (0, 0, width, height);
        g.setColour (NovaColours::accent);
        g.fillRect (0, 0, 3, height);
    }

    g.setColour (preset.isUser ? NovaColours::accent2 : (selected ? NovaColours::text : NovaColours::text.withAlpha (0.8f)));
    g.setFont (FontOptions (14.0f));
    g.drawText (preset.name, 12, 0, width - 70, height, Justification::centredLeft, true);

    g.setColour (NovaColours::textDim);
    g.setFont (FontOptions (11.0f));
    g.drawText (preset.category, width - 62, 0, 56, height, Justification::centredRight);
}

void NovaAudioProcessorEditor::selectedRowsChanged (int lastRowSelected)
{
    if (updatingList || ! isPositiveAndBelow (lastRowSelected, (int) filtered.size()))
        return;

    proc.setCurrentProgram (filtered[(size_t) lastRowSelected]);
    syncToProcessor();
}
