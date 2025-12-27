#include <jni.h>
#include <string>
#include <stdlib.h>
#include <unistd.h>
#include <android/asset_manager.h>
#include <android/asset_manager_jni.h>
#include <strstream>


#include "include/vrv/toolkit.h"
#import "include/midi/MidiFile.h"

using namespace vrv;
using namespace smf;


vrv::Toolkit* tookitRef;
extern "C" JNIEXPORT jstring JNICALL
Java_com_coolapp_drumnotation_buss_musiclib_VerovioUtils_stringFromJNI(
        JNIEnv* env,
        jobject thiz) {
    std::string hello = "Hello from C++ veroviolib";
    return env->NewStringUTF(hello.c_str());
}

/*
 * 使用java对象中存储的toolkit地址，得到toolkit对象
 */
vrv::Toolkit* GetNativeToolkitFromObj(JNIEnv *env, jobject obj){
    jclass objClazz = (jclass)env->GetObjectClass(obj);//obj为对应的Java对象
    if (objClazz == NULL){
        //LOGE("env->GetObjectClass return null.");
        return nullptr;
    }
    jfieldID fid = env->GetFieldID(objClazz, "nativeToolkitAddr", "J");
    if(fid == NULL){
        //LOGE("env->GetFieldID error.");
        return nullptr;
    }
    jlong p = (jlong)env->GetLongField(obj, fid);
    return (vrv::Toolkit *)p;
}




extern "C" JNIEXPORT jstring JNICALL
Java_com_coolapp_drumnotation_buss_musiclib_VerovioUtils_renderToSvg(
        JNIEnv* env,
        jobject thiz,jstring path,jstring option) {

    LogError("renderToSvg.");
    vrv::Toolkit* toolkit=(vrv::Toolkit*)tookitRef;//GetNativeToolkitFromObj(env,thiz);
    std::string pathStr = env->GetStringUTFChars(path,0);
    toolkit->LoadFile(pathStr);
    std::string optionStr = env->GetStringUTFChars(option,0);

    bool ores=toolkit->SetOptions(optionStr);
    toolkit->RedoLayout();
    std::string result="";
    LogError("Cannot parse JSON result.");
    for(int i=0;i<toolkit->GetPageCount();i++)
    {
        std::string tempresult =toolkit->RenderToSVG(1+i);
        result=result+tempresult;
    }
    std::string elem=toolkit->GetElementsAtTime(1);

    LogError("Cannot parse JSON GetElement.");

    jlong toolkitaddr=(jlong)toolkit;
    jclass clazz = env->FindClass( "com/coolapp/drumnotation/buss/musiclib/VerovioUtils");
    jmethodID method1 = env->GetMethodID(clazz,"didRenderSVG","(J)V");

    int scal=toolkit->GetScale();
    //回调java 重新设置toolkit地址
    env->CallVoidMethod(thiz, method1,toolkitaddr);
    return env->NewStringUTF(result.c_str());
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_coolapp_drumnotation_buss_musiclib_VerovioUtils_renderToMidi(
        JNIEnv* env,
        jobject thiz,jstring path,jstring filename,jstring option) {


    vrv::Toolkit* toolkit=GetNativeToolkitFromObj(env,thiz);
    std::string pathStr = env->GetStringUTFChars(path,0);
    bool re=toolkit->LoadFile(pathStr);

//
    std::string optionStr = env->GetStringUTFChars(option,0);
    toolkit->SetOptions(optionStr);
    toolkit->RedoLayout();
    std::string fileName = env->GetStringUTFChars(filename,0);
    bool res=toolkit->RenderToMIDIFile(fileName);
    std::string hello = "Hello from C++";
    smf::MidiFile file=smf::MidiFile(fileName);

    jlong toolkitaddr=(jlong)toolkit;
    jclass clazz = env->FindClass( "com/coolapp/drumnotation/buss/musiclib/VerovioUtils");
    jmethodID method1 = env->GetMethodID(clazz,"didRenderSVG","(J)V");


    //回调java 重新设置toolkit地址
    env->CallVoidMethod(thiz, method1,toolkitaddr);

    return env->NewStringUTF(fileName.c_str());
}
extern "C" JNIEXPORT jstring JNICALL
Java_com_coolapp_drumnotation_buss_musiclib_VerovioUtils_renderToMidiQueue(
        JNIEnv* env,
        jobject thiz,jstring path,jstring option) {
    LogError("renderToMidiQueue.");
    vrv::Toolkit* toolkit=(vrv::Toolkit*)tookitRef;//GetNativeToolkitFromObj(env,thiz);
//    std::string pathStr = env->GetStringUTFChars(path,0);
//    toolkit->LoadFile(pathStr);
//
////
//    std::string optionStr = env->GetStringUTFChars(option,0);
//    toolkit->SetOptions(optionStr);
//    toolkit->RedoLayout();
    std::string res=toolkit->RenderToTimemap();


    //to svg
    for(int i=0;i<toolkit->GetPageCount();i++)
    {
        std::string tempresult =toolkit->RenderToSVG(1+i);

    }
//
//    jlong toolkitaddr=(jlong)toolkit;
//    jclass clazz = env->FindClass( "com/coolapp/drumnotation/buss/musiclib/VerovioUtils");
//    jmethodID method1 = env->GetMethodID(clazz,"didRenderSVG","(J)V");
//
//
//    //回调java 重新设置toolkit地址
//    env->CallVoidMethod(thiz, method1,toolkitaddr);

    return env->NewStringUTF(res.c_str());
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_coolapp_drumnotation_buss_musiclib_VerovioUtils_getMidiValueForElement(
        JNIEnv* env,
        jobject thiz,jstring element,jstring option) {

    LogError("getMidiValueForElement.");
    vrv::Toolkit* toolkit=tookitRef;//GetNativeToolkitFromObj(env,thiz);
    std::string pathStr = env->GetStringUTFChars(element,0);
    std::string res="";
    if(tookitRef== NULL)
    {
        return env->NewStringUTF(res.c_str());
    }
    res = toolkit->GetMIDIValuesForElement(pathStr);

//
    jlong toolkitaddr=(jlong)toolkit;
    jclass clazz = env->FindClass( "com/coolapp/drumnotation/buss/musiclib/VerovioUtils");
    jmethodID method1 = env->GetMethodID(clazz,"didRenderSVG","(J)V");


    //回调java 重新设置toolkit地址
    env->CallVoidMethod(thiz, method1,toolkitaddr);

    return env->NewStringUTF(res.c_str());
}
extern "C" JNIEXPORT jlong JNICALL
Java_com_coolapp_drumnotation_buss_musiclib_VerovioUtils_initToolkit(
        JNIEnv* env,
        jobject thiz,jstring path) {
    std::string pathStr = env->GetStringUTFChars(path,0);


    vrv::Toolkit* toolkit=new vrv::Toolkit(false);
    toolkit->SetResourcePath(pathStr);
    tookitRef= toolkit;//env->NewGlobalRef(reinterpret_cast<jobject>(toolkit));
    jlong toolkitaddr=(jlong)toolkit;
    return toolkitaddr;
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_coolapp_drumnotation_buss_musiclib_VerovioUtils_getElementAtTime(
        JNIEnv* env,
        jobject  thiz,jfloat ms,jstring option) {

    vrv::Toolkit* toolkit=tookitRef;//GetNativeToolkitFromObj(env,thiz);
    std::string optionStr = env->GetStringUTFChars(option,0);

    std::string res="";

    if(tookitRef== NULL)
    {
        return env->NewStringUTF(res.c_str());
    }

        //获取note信息
        std::string elementStr= toolkit->GetElementsAtTime(ms);
        jsonxx::Object elementJson;


         if(elementStr.size()<15)
        {
            return env->NewStringUTF(res.c_str());
        }

        // Read JSON options
        if (!elementJson.parse(elementStr)) {
            LogError("Cannot parse JSON std::string.");

        }
        jsonxx::Array aa=elementJson.get<jsonxx::Array>("notes");
        std::string noteid="";
        if(aa.size()>0)
        {
            noteid=aa.get<std::string>(aa.size()-1);

            res = toolkit->GetElementAttr(noteid);

    }
    res=elementStr;

    jlong toolkitaddr=(jlong)toolkit;
    jclass clazz = env->FindClass( "com/coolapp/drumnotation/buss/musiclib/VerovioUtils");
    jmethodID method1 = env->GetMethodID(clazz,"didRenderSVG","(J)V");


    //回调java 重新设置toolkit地址
    env->CallVoidMethod(thiz, method1,toolkitaddr);

    return env->NewStringUTF(res.c_str());
}



extern "C" JNIEXPORT void JNICALL
Java_com_coolapp_drumnotation_buss_musiclib_VerovioUtils_stop(
        JNIEnv* env,
        jobject  thiz) {



    jclass clazz = env->FindClass( "com/coolapp/drumnotation/buss/musiclib/VerovioUtils");
    jmethodID method1 = env->GetMethodID(clazz,"fmodDidUpdate", "(IIIII)V");


    //回调java
    env->CallVoidMethod(thiz, method1,1,1,1,1,1);

}

extern "C" JNIEXPORT void JNICALL
Java_com_coolapp_drumnotation_buss_musiclib_VerovioUtils_releaseToolkit(
        JNIEnv* env,
        jobject  thiz) {

    if(tookitRef!= NULL)
    {
        delete tookitRef;
    }

}

extern "C" JNIEXPORT jint JNICALL
Java_com_coolapp_drumnotation_buss_musiclib_VerovioUtils_getInstrumentType(
        JNIEnv* env,
        jobject thiz) {
        data_MIDINAMES type=MIDINAMES_Bass_Drum_1;

//    vrv::Toolkit* toolkit=tookitRef;//GetNativeToolkitFromObj(env,thiz);
//    std::string pathStr = env->GetStringUTFChars(element,0);
//    std::string res="";
//    if(tookitRef== NULL)
//    {
//        return env->NewStringUTF(res.c_str());
//    }
//    res = toolkit->GetMIDIValuesForElement(pathStr);
//
////
//    jlong toolkitaddr=(jlong)toolkit;
//    jclass clazz = env->FindClass( "com/coolapp/drumnotation/buss/musiclib/VerovioUtils");
//    jmethodID method1 = env->GetMethodID(clazz,"didRenderSVG","(J)V");
//
//
//    //回调java 重新设置toolkit地址
//    env->CallVoidMethod(thiz, method1,toolkitaddr);

    return type;
}

