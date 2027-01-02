//-------------------------------------------------------------------------------------------
// File:        Crtc.cpp
//
// Description: 
//-------------------------------------------------------------------------------------------

#include "stdafx.h"
#include "cpcCrtc.h"
#include "cpcMachine.h"
#include "cpcGateArray.h"


namespace CPC {

    /*static*/ const cpcByte CCrtc::s_registerMasks[NUM_REGISTERS] = {
        0xFF,   // R0
        0xFF,   // R1
        0xFF,   // R2
        0xFF,   // R3 -- TODO: Depending on the CRTC type, this can be either 0x0F or 0xFF.
        0x7F,   // R4
        0x1F,   // R5
        0x7F,   // R6
        0x7F,   // R7
        0x03,   // R8
        0x1F,   // R9
        0x7F,   // R10
        0x1F,   // R11
        0x3F,   // R12
        0xFF,   // R13
        0x3F,   // R14
        0xFF,   // R15
        0x3F,   // R16
        0xFF,   // R17
    };


    //----------------------------------------------------------------------------
    /**
    **
    */
    CCrtc::CCrtc(CMachine *machine) : inherited(machine)
    {
        Reset();
    }

    //----------------------------------------------------------------------------
    /**
    ** ResetVars
    */
    void CCrtc::ResetVars()
    {
        m_selectedRegister = HORIZONTAL_TOTAL;
        m_hcc = 0;
        m_hsc = 0;
        m_vcc = 0;
        m_vlc = 0;
        m_vtac = 0;
        m_vsc = 0;
        m_currentAddress.ma = 0;
        m_currentAddress.ra = 0;
        m_displayEnabledH = true;
        m_displayEnabledV = true;
        m_hSyncState = false;
        m_vSyncState = false;

        for (int i = 0; i < NUM_REGISTERS; i++)
        {
            m_registers[i] = 0;
        }
        m_registers[HORIZONTAL_TOTAL] = 63;
        m_registers[VERTICAL_TOTAL] = 38;
    }

    //----------------------------------------------------------------------------
    /**
    ** FreeVars
    */
    void CCrtc::FreeVars()
    {
        //...
    }

    //----------------------------------------------------------------------------
    /**
    **
    */
    /*virtual*/ void CCrtc::Reset()
    {
        // Reset members
        ResetVars();
    }

    //----------------------------------------------------------------------------
    /**
    **
    */
    void CCrtc::TakeSnapshot(Snapshot* snapshot) const
    {
        snapshot->selectedRegister = m_selectedRegister;
        std::copy(std::begin(m_registers), std::end(m_registers), std::begin(snapshot->registers));
    }

    //----------------------------------------------------------------------------
    /**
    **
    */
    void CCrtc::ApplySnapshot(const Snapshot& snapshot)
    {
        m_selectedRegister = snapshot.selectedRegister;
        std::copy(std::begin(snapshot.registers), std::end(snapshot.registers), std::begin(m_registers));
    }

    //----------------------------------------------------------------------------
    /**
    **
    */
    void CCrtc::SelectRegister(ERegister reg)
    {
        m_selectedRegister = (ERegister)(reg & 0x1F);
    }

    //----------------------------------------------------------------------------
    /**
    **
    */
    cpcByte CCrtc::ReadSelectedRegister() const
    {
        return (m_selectedRegister < NUM_REGISTERS ? m_registers[m_selectedRegister] : 0);
    }

    //----------------------------------------------------------------------------
    /**
    **
    */
    void CCrtc::WriteSelectedRegister(cpcByte value)
    {
        if (m_selectedRegister < NUM_REGISTERS)
        {
            m_registers[m_selectedRegister] = value & s_registerMasks[m_selectedRegister];
        }
    }

    //----------------------------------------------------------------------------
    /**
    **
    */
    void CCrtc::Run(unsigned numCycles)
    {
        for (unsigned i = 0; i < numCycles; i++)
        {
            // Advance 1 character per 1us cycle.
            UpdateHorizontal();
        }
    }

    //----------------------------------------------------------------------------
    /**
    **
    */
    void CCrtc::UpdateHorizontal()
    {
        // Advance 1 character.
        m_hcc++;
        m_currentAddress.ma++;

        // Check for end of displayed area
        if (m_hcc == m_registers[HORIZONTAL_DISPLAYED])
        {
            // Disable display.
            // Display is enabled (horizontally) if character column is in the range [0, HORIZONTAL_DISPLAYED).
            // When enabled, Gate-Array reads bytes from RAM to generate video signal.
            // When disabled, Gate-Array uses border color to generate video signal.
            m_displayEnabledH = false;
        }

        // Check for end of a CRTC scan line
        cpcByte horizontalTotal = m_registers[HORIZONTAL_TOTAL] + 1;
        if (m_hcc == horizontalTotal)
        {
            // At this point, monitor raster is right past the left border.
            // Gate-Array starts reading bytes from RAM to generate video signal (if vertical position is in visible area too).
            // Re-enable display.
            // Edge case: If Horizontal Displayed (R1) == 0, don't re-enable display.
            m_displayEnabledH = (m_registers[HORIZONTAL_DISPLAYED] != 0);
            // Move to next scan line.
            m_hcc = 0;
            m_currentAddress.ma -= horizontalTotal;
            UpdateVertical();
        }

        // Check for HSYNC start/end
        cpcByte hSyncWidth = (m_registers[SYNC_WIDTHS] & 0x0F);
        if (!m_hSyncState)      // If HSYNC is currently *not* active...
        {
            // Check for HSYNC start position
            if (m_hcc == m_registers[HORIZONTAL_SYNC_POSITION])     // At HSYNC's rising edge?
            {
                // Start of HSYNC detected.
                // Edge case: HSYNC Width is 0
                if (hSyncWidth > 0)
                {
                    // Monitor starts moving its beam to the beginning of next raster line.
                    m_hSyncState = true;
                    // Notify the Gate Array that HSYNC's rising edge just occured.
                    GetMachine()->GetGateArray()->OnCrtcHSyncBegin();
                }
            }
        }
        else
        {
            // Check for HSYNC end position
            m_hsc = (m_hsc + 1) & 0x0F;

            if (m_hsc == hSyncWidth)
            {
                // Monitor starts rasterizing next raster line (note that the CRTC remains on the current scan line for a few more characters).
                // DISPLAY_ENABLED signal is still OFF, which means the left border is starting to be rasterized.
                m_hSyncState = false;
                m_hsc = 0;
                // Notify the Gate Array that HSYNC's falling edge just occured. The Gate Array uses HSYNC and VSYNC to generate interrupts.
                GetMachine()->GetGateArray()->OnCrtcHSyncEnd();
            }
        }
    }

    //----------------------------------------------------------------------------
    /**
    **
    */
    void CCrtc::UpdateVertical()
    {
        if (m_vtac <= 0)      // If *not* currently adding extra scan lines at the end of the current CRTC frame...
        {
            // Advance 1 scan line.
            m_vlc++;
            m_currentAddress.ra++;

            // If VSYNC is active, check whether it is time for it to go inactive.
            if (m_vSyncState)
            {
                m_vsc--;
                if (m_vsc == 0)
                {
                    // Monitor starts rasterizing top raster line (note that CRTC doesn't reset character row count yet).
                    // Also, DISPLAY_ENABLED signal is still OFF, which means the top border is starting to be rasterized.
                    m_vSyncState = false;
                    // Notify the Gate Array that VSYNC's falling edge just occured. The Gate Array uses HSYNC and VSYNC to generate interrupts.
                    GetMachine()->GetGateArray()->OnCrtcVSyncEnd();
                }
            }

            // Is it time to advance to the next character row?
            if (m_vlc == m_registers[MAXIMUM_SCAN_LINE_ADDRESS] + 1)
            {
                // Advance 1 character row.
                m_vcc = (m_vcc + 1) & 0x7F;   // VCC is a 7-bit counter, e.g. it wraps around after 127.
                m_currentAddress.ma += m_registers[HORIZONTAL_DISPLAYED];
                m_currentAddress.ra = 0;
                m_vlc = 0;

                // Check for end of displayed area
                if (m_vcc == m_registers[VERTICAL_DISPLAYED])
                {
                    // Disable display.
                    m_displayEnabledV = false;
                }

                // Check for end of a CRTC frame
                cpcByte verticalTotal = m_registers[VERTICAL_TOTAL] + 1;
                if (m_vcc == verticalTotal)    // At the end of current CRTC frame?
                {
                    // If Vertical Total Adjust (R5) > 0, we need to add a few extra scan lines before ending the current CRTC frame.
                    if (m_registers[VERTICAL_TOTAL_ADJUST] > 0)
                    {
                        // Add the requested extra scan lines.
                        m_vtac = m_registers[VERTICAL_TOTAL_ADJUST];
                    }
                    else
                    {
                        // End current CRTC frame.
                        HandleEndOfFrame();
                    }
                }

                // Check for VSYNC start
                if (!m_vSyncState)
                {
                    if (m_vcc == m_registers[VERTICAL_SYNC_POSITION])    // At VSYNC rising edge?
                    {
                        // Monitor starts moving its beam to the beginning of top raster line.
                        m_vSyncState = true;
                        m_vsc = (m_registers[SYNC_WIDTHS] & 0xF0) >> 4;
                        if (m_vsc == 0)
                        {
                            m_vsc = 16;
                        }
                        // Notify the Gate Array that VSYNC's rising edge just occured.
                        GetMachine()->GetGateArray()->OnCrtcVSyncBegin();
                    }
                }
            }
        }
        else
        {
            // We are adding extra scan lines at the start of the frame (i.e. right after VSYNC goes off) as per the value contained in R5 (VERTICAL TOTAL ADJUST).
            m_vtac--;
            if (m_vtac == 0)
            {
                // End current CRTC frame.
                HandleEndOfFrame();
            }
        }
    }

    //----------------------------------------------------------------------------
    /**
    **
    */
    void CCrtc::HandleEndOfFrame()
    {
        // At this point, monitor raster is right past the top border vertically and right past the left border horizontally.
        // Re-enable display.
        m_displayEnabledV = true;
        m_vcc = 0;
        m_currentAddress.ma = (m_registers[START_ADDRESS_HIGH] << 8) | m_registers[START_ADDRESS_LOW];
    }

    //----------------------------------------------------------------------------
    /**
    **
    */
    bool CCrtc::RespondToReadPortRequest(cpcWord port, cpcByte* outValue)
    {
        KMASSERT(outValue != nullptr);

        bool bRet = false;

        //
        // CRTC port --> Bit 14 == 0
        //

        // CRTC port?
        if (!(port & 0x4000))    // If bit 14 is cleared...
        {
            // Bits 9,8 select the function:
            //   1,0 --> Depends on the CRTC type - CRTC types 0/2: ??? (&FF on the CPC), CRTC type 1: Read Status Register, CRTC types 3/4: Read from selected internal 6845 register
            //   1,1 --> Read from selected internal 6845 register

            int function;
            function = (port & 0x0300) >> 8;
            switch (function)
            {
                // CRTC types 0/2: The CRTC doesn't respond and leaves the data bus floating. On the CPC, &FF is always read thanks to the pull-up resistors.
                // CRTC type 1: Read Status Register
                // CRTC types 3/4: Read from selected internal 6845 register
                case 2:
                {
                    //
                    // TODO: Implement CRTC type 1, 3 and 4 behavior.
                    //
                    break;    // Don't respond; CMachine will return &FF.
                }

                // Read from selected internal 6845 register
                case 3:
                {
                    // The commented-out line is the correct one. However, it makes the Batman Forever demo to identify the CRTC type as 0, which is correct,
                    // but CPCPhoenix doesn't emulate it properly yet. So, for now, we return &FF to make the demo think it's a CRTC type 4, which mostly works.
                    // TODO: Fix CRTC type 0 behavior.
                    //////*outValue = ((m_selectedRegister >= START_ADDRESS_HIGH) && (m_selectedRegister <= START_ADDRESS_LOW) ? ReadSelectedRegister() : 0x00);
                    *outValue = 0xFF;
                    bRet = true;
                    break;
                }
            }
        }

        return bRet;
    }

    //----------------------------------------------------------------------------
    /**
    **
    */
    void CCrtc::RespondToWritePortRequest(cpcWord port, cpcByte value)
    {
        //
        // CRTC port --> Bit 14 == 0
        //

        // CRTC port?
        if (!(port & 0x4000))    // If bit 14 is cleared...
        {
            // Bits 9,8 select the function:
            //   0,0 --> Register select
            //   0,1 --> Register write

            switch ((port & 0x0300) >> 8)
            {
                // Register select
                case 0: SelectRegister((ERegister)value); break;
                // Register write
                case 1: WriteSelectedRegister(value); break;
            }
        }
    }

} //namespace CPC
