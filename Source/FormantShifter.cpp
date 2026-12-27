#include "FormantShifter.h"
#include <cmath>
FormantShifter::FormantShifter() : fft(11) {
    win.calloc(fftSize); inL.calloc(fftSize); inR.calloc(fftSize);
    outL.calloc(fftSize); outR.calloc(fftSize);
    mag.calloc(fftSize/2+1); phs.calloc(fftSize/2+1);
    for (int i=0;i<fftSize;++i) win[i]=0.5f*(1.0f-std::cos(2.0f*juce::MathConstants<float>::pi*i/fftSize));
}
FormantShifter::~FormantShifter()=default;
void FormantShifter::prepareToPlay(double s,int){ sr=s; reset(); }
void FormantShifter::reset(){ inL.clear(sizeof(float)*fftSize); inR.clear(sizeof(float)*fftSize);
    outL.clear(sizeof(float)*fftSize); outR.clear(sizeof(float)*fftSize); idx=0; curShift=0; }
void FormantShifter::setFormantShift(float v){ fShift=juce::jlimit(-24.0f,24.0f,v); }
void FormantShifter::setMix(float v){ mix=juce::jlimit(0.0f,1.0f,v/10.0f); }
void FormantShifter::setSmooth(float v){ sm=juce::jlimit(0.0f,1.0f,v/10.0f); }
void FormantShifter::setBypass(bool b){ bypass=b; }
void FormantShifter::setLiveMode(bool l){ live=l; }
float FormantShifter::smooth(float c,float t,float s){ float k=1.0f-std::exp(-1.0f/(s*200.0f+1.0f)); return c+k*(t-c); }
void FormantShifter::shift(juce::HeapBlock<float>& m, juce::HeapBlock<float>& p, float r){
    int n=fftSize/2+1; juce::HeapBlock<float> nm,np; nm.calloc(n); np.calloc(n);
    for(int i=0;i<n;++i){ float sp=static_cast<float>(i)/r; int si=static_cast<int>(sp);
        if(si>=0&&si<n-1){ float fr=sp-si; nm[i]=m[si]*(1-fr)+m[si+1]*fr; np[i]=p[si]*(1-fr)+p[si+1]*fr; } }
    m=nm; p=np;
}
void FormantShifter::processBlock(juce::AudioBuffer<float>& buf, juce::AudioPlayHead::CurrentPositionInfo&){
    int ch=buf.getNumChannels(), ns=buf.getNumSamples();
    const float* L=buf.getReadPointer(0); const float* R=ch>1?buf.getReadPointer(1):nullptr;
    curShift=smooth(curShift,fShift,curSm); curMix=smooth(curMix,mix,curSm); curSm=smooth(curSm,sm,0.3f);
    if(bypass||(live&&std::abs(curShift)<0.01f)) return;
    float ratio=std::pow(2.0f,curShift/12.0f);
    for(int s=0;s<ns;++s){
        inL[idx]=L[s]; inR[idx]=R?R[s]:L[s]; idx++;
        if(idx>=hopSize){ idx=0;
            juce::dsp::Complex<float> fdL[2048], fdR[2048];
            for(int i=0;i<fftSize;++i){ fdL[i].real(inL[i]*win[i]); fdL[i].imag(0); fdR[i].real(inR[i]*win[i]); fdR[i].imag(0); }
            fft.performRealOnlyForwardTransform(fdL,true); fft.performRealOnlyForwardTransform(fdR,true);
            for(int i=0;i<=fftSize/2;++i){ mag[i]=std::abs(fdL[i]); phs[i]=std::arg(fdL[i]); } shift(mag,phs,ratio);
            for(int i=0;i<=fftSize/2;++i){ fdL[i].real(mag[i]*std::cos(phs[i])); fdL[i].imag(mag[i]*std::sin(phs[i])); }
            for(int i=fftSize/2+1;i<fftSize;++i){ fdL[i].real(fdL[fftSize-i].real()); fdL[i].imag(-fdL[fftSize-i].imag()); }
            fft.performRealOnlyInverseTransform(fdL);
            for(int i=0;i<fftSize;++i) outL[i]+=fdL[i].real()*win[i];
            for(int i=0;i<=fftSize/2;++i){ mag[i]=std::abs(fdR[i]); phs[i]=std::arg(fdR[i]); } shift(mag,phs,ratio);
            for(int i=0;i<=fftSize/2;++i){ fdR[i].real(mag[i]*std::cos(phs[i])); fdR[i].imag(mag[i]*std::sin(phs[i])); }
            for(int i=fftSize/2+1;i<fftSize;++i){ fdR[i].real(fdR[fftSize-i].real()); fdR[i].imag(-fdR[fftSize-i].imag()); }
            fft.performRealOnlyInverseTransform(fdR);
            for(int i=0;i<fftSize;++i) outR[i]+=fdR[i].real()*win[i];
            std::memmove(inL.get(),inL.get()+hopSize,sizeof(float)*(fftSize-hopSize));
            std::memmove(inR.get(),inR.get()+hopSize,sizeof(float)*(fftSize-hopSize));
            std::memset(inL.get()+(fftSize-hopSize),0,sizeof(float)*hopSize);
            std::memset(inR.get()+(fftSize-hopSize),0,sizeof(float)*hopSize);
        }
        float d=1-curMix, w=curMix;
        buf.setSample(0,s,L[s]*d+outL[s%fftSize]*w);
        if(ch>1) buf.setSample(1,s,(R?R[s]:L[s])*d+outR[s%fftSize]*w);
    }
}