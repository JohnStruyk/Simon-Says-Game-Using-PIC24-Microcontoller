#ifndef RANDOMADC_H
#define	RANDOMADC_H

#ifdef	__cplusplus
extern "C" {
#endif
    void adc_init(); // Initialize and configure the ADC
    void initRandomSeed(void); // Initialize random seed for ADC
#ifdef	__cplusplus
}
#endif

#endif	/* RANDOMADC_H */

