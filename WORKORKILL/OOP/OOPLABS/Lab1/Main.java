public class Main {
    public static void main(String[] args) {
        ParenthesesValidator validator = new ParenthesesValidator();

        //input 
        String[] inputs = {
                "()",
                ")((()))",
                "(",
                "(())((()())())",
                "(())",
                "(())(()",
                "((((((",
                ")))))"
        };

        // run + output
        for(int i = 0; i < inputs.length; i++) {
            boolean result = validator.isValid(inputs[i]);
            System.out.println("Result \"" + inputs[i] + "\": " + result + "\n");
        }

        // input //TRACE, INFO, WARN, ERROR                     
        Logger.setLevel(LogLevel.TRACE);       //t l n m r                 
        Logger.setFormat("[%l] %n: %m (%r)");                   
                                                                                                           
        for (int i = 0; i < inputs.length; i++) {
            boolean result = ParaValid.isValid(inputs[i]);
            System.out.println("Result \"" + inputs[i] + "\": " + result);
        }
        Logger.setLevel(LogLevel.TRACE);       //t l n m r                 
        Logger.setFormat("%m (%r)");                   
                                                                                                           
        for (int i = 0; i < inputs.length; i++) {
            boolean result = validator.isValid(inputs[i]);
            System.out.println("Result \"" + inputs[i] + "\": " + result);
        }
    }
}
