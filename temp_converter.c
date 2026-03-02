#include <stdio.h>

/*
  Conversion Functions:
  Convert the given input temperature scale to a new temperature target.
*/
float celsius_to_fahrenheit (float celsius) {
    return ((9.0/5.0) * celsius) + 32;
}

float fahrenheit_to_celsius (float fahrenheit) {
    return (5.0/9.0) * (fahrenheit - 32);
}

float celsius_to_kelvin (float celsius) {
    return celsius + 273.15;
}

float kelvin_to_celsius (float kelvin) {
    return kelvin - 273.15;
}

/*
  Categorization Function: 
  Labels and displays message for each level of temperature in celsius.
*/
void categorize_temperature (float celsius) {
    if (celsius < 0) {
        printf("Freezing. Stay indoors.\n");

    } else if (celsius <= 10) {
        
        printf("Cold. Wear a jacket.\n");

    } else if (celsius <= 25) {
        printf("Comfortable. Enjoy the weather.\n");

    } else if (celsius <= 35){
        printf("Hot. Stay hydrated.\n");

    } else{
        printf("Extreme Heat. Avoid going outside.\n");
    }
}

/*
  Option for Retry Function:
  Gives the user the option if they want to try again after their error.
*/
int option_retry() {
    char retry;
    printf("Would you like to try again (y/n)?: ");
    scanf(" %c", &retry);
    return (retry == 'y');
}
 
int main(){
    float temp;
    int scale, target;

    while (1) {
        // Ask for the input temperature while validating the input
        printf("Enter the temperature: ");
        if (scanf("%f", &temp) != 1) {
            printf("\nError: Not a valid temperature.\n");
            while (getchar() != '\n'); // Clear the input buffer

            // Ask to try again
            if (option_retry()) {
                printf("\n");
                continue; // Start over if invalid
            }

            break; // Break if yes was not selected
        }

        // Ask for the temperature scale while validating the input
        printf("Choose the temperature scale (Fahrenheit = 1, Celsius = 2, Kelvin = 3): ");
        if (scanf("%d", &scale) != 1) {
            printf("\nError: Not a valid scale.\n");
            while (getchar() != '\n'); // Clear the input buffer
            
            // Ask to try again
            if (option_retry()) {
                printf("\n");
                continue; // Start over if invalid
            }

            break; // Break if yes was not selected
        }

        // Convert input to Celsius for standard conversions and set the input scale
        float temp_celsius;
        char input_scale;
        if (scale == 1) {
            temp_celsius = fahrenheit_to_celsius(temp);
            input_scale = 'F';

        } else if (scale == 2) {
            temp_celsius = temp;
            input_scale = 'C';

        } else if (scale == 3) {

            if (temp < 0) {
                printf("\nError: Kelvin cannot be negative.\n");

                // Ask to try again 
                if (option_retry()) {
                    printf("\n");
                    continue; // Start over if invalid
                }

                break; // Break if yes was not selected
            }

            temp_celsius = kelvin_to_celsius(temp);
            input_scale = 'K';

        } else {
            printf("\nError: Not a valid scale.\n");

            // Ask to try again
            if (option_retry()) {
                printf("\n");
                continue; // Start over if invalid
            }

            break; // Break if yes was not selected
        }

        // Check for extreme temperatures and if found, jump back to condition check of the while loop
        if (temp_celsius < -95 || temp_celsius > 65) {
            printf("\nError: Temperature not realistic.\n");

            // Ask to try again
            if (option_retry()) {
                printf("\n");
                continue; // Start over if invalid
            }

            break; // Break if yes was not selected
        }

        // Get input for the scale to convert to
        printf("Choose the conversion target (Fahrenheit = 1, Celsius = 2, Kelvin = 3): ");
        if (scanf("%d", &target) != 1) {
            printf("\nError: Not a valid target.\n");
            while (getchar() != '\n');  // Clear the input buffer

            // Ask to try again
            if (option_retry()) {
                printf("\n");
                continue; // Start over if invalid
            }

            break; // Break if yes was not selected
        }

        // Not allowed to convert to the same scale, so jump back to condition check of the while loop
        if (scale == target) {
            printf("\nError: Input and target scales are the same.\n");

            // Ask to try again
            if (option_retry()) {
                printf("\n");
                continue; // Start over if invalid
            }

            break; // Break if yes was not selected
        }

        // Based on the target, convert to that temperature scale and set the target
        float new_temp;
        char target_scale;
        if (target == 1) {
            new_temp = celsius_to_fahrenheit(temp_celsius);
            target_scale = 'F';

        } else if (target == 2) {
            new_temp = temp_celsius;
            target_scale = 'C';

        } else if (target == 3) {
            new_temp = celsius_to_kelvin(temp_celsius);
            target_scale = 'K';

        } else {
            printf("\nError: Not a valid target.\n");

            // Ask to try again
            if (option_retry()) {
                printf("\n");
                continue; // Start over if invalid
            }

            break; // Break if yes was not selected
        }

        // Output to display
        printf("\n%.2f (%c) converts to %.2f (%c).\n", temp, input_scale, new_temp, target_scale);

        // Call the categorize_temperature function
        categorize_temperature(temp_celsius);

        // Successfully converted, exit the loop
        break;
    }

return 0;

}