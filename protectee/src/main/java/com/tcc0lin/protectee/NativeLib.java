package com.tcc0lin.protectee;

public class NativeLib {

    // Used to load the 'protectee' library on application startup.
    static {
        System.loadLibrary("protectee");
    }

    /**
     * A native method that is implemented by the 'protectee' native library,
     * which is packaged with this application.
     */
}