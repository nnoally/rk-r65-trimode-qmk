# R65 Tri-mode (rk839, 342d:e47f)

Port to upstream QMK of the Hangsheng/sdk66 R75Pro tri-mode code, adapted to the Royal Kludge R65 tri-mode ISO (WB32FQ95).
Pins, matrix, keymap and LED map were recovered from the stock firmware rk839uk_3m_via_v14.

    qmk compile -kb rk/r65_trimode -km default

Bootloader: Fn+RShift+Esc, or hold Esc while plugging in (erases settings).
