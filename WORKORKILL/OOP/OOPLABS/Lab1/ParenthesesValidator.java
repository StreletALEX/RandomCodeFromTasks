public class ParenthesesValidator {

    //logger pentru problema data
    private static final Logger logger = new Logger("Parentheses");

    public static boolean isValid(String input) {

        int open = 0;      
        boolean valid = true;

        // parcurgem sirul 
        for (int i = 0; i < input.length(); i++) {
            char c = input.charAt(i);

            if (c == '(') {
                open++;
                logger.trace("Opening parenthesis found at position " + i);
            } else if (c == ')') {
                if (open > 0) {
                    open--;
                    logger.info("Matching pair found: '(' closed at position " + i);
                } else {
                    // paranteza inchisa fara nici o paranteza deschisa inainte
                    logger.warn("Closing parenthesis at position " + i
                            + " has no opening parenthesis to match");
                    valid = false;
                    break;
                }
            }
        }

        // parantezele '(' care au ramas deschise
        if (valid && open > 0) {
            logger.warn(open + " opening parenthesis(es) never closed");
            valid = false;
        }

        // INFO: rezultatul final al validarii
        logger.info("Validation result for \"" + input + "\": " + valid);

        // ERROR: daca sirul este invalid, il afisam si explicam de ce
        if (!valid) {
            logger.error("The string \"" + input + "\" is invalid: "
                    + "its parentheses are not correctly matched");
        }
        return valid;
    }
}
