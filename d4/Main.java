import java.io.BufferedReader;
import java.io.FileReader;
import java.util.Arrays;

public class Main {
  public static void main(String[] args) throws Exception {

    String path = "d4/input.txt";

    try (BufferedReader bfro = new BufferedReader(new FileReader(path))) {
      String st;

      int result = 0;
      while ((st = bfro.readLine()) != null)
        result += solve(st);

      System.out.println("result: " + result);
    }
  }

  public static int solve(String barcode) {

        int width = 1;

        while (width < barcode.length()) {
            int height = barcode.length()/width + (barcode.length() % width != 0 ? 1 : 0);

            char[] instructions = new char[width];
            Arrays.fill(instructions, '?');

            boolean solved = true;

            int i = 0;
            outer:
            while (i < width) {
                int j = 0;
                while(j < height) {
                    char c = '?';
                    if (j*width + i < barcode.length()) {
                        c = barcode.charAt(j*width + i);
                    }

                    if (c == '?') {
                    } else if (c == instructions[i]) {
                    } else if (instructions[i] == '?') {
                        instructions[i] = c;
                    } else {
                        solved = false;
                        break outer;
                    }
                
                    j++;                    
                }

                i++;
            }

            if (solved) {
                break;
            }

            width++;            
        }


        return width;
    };

}
