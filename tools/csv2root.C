// CSV 데이터를 ROOT TTree 로 변환한다. 배포 디렉터리 하나씩 변환.
//
//   root -l -b -q 'tools/csv2root.C("data/release1")'
//   root -l -b -q 'tools/csv2root.C("data/release2")'
//
// 결과: <dir>/rip_detector.root
//   TTree runN_physics, runN_calib : energy (keV), time (day), psd
//   TTree runlog : run (string), start_day, stop_day
// 디렉터리에 있는 run1_*, run2_* 파일만 변환한다.

#include <fstream>
#include <string>
#include "TFile.h"
#include "TTree.h"
#include "TString.h"
#include "TSystem.h"

static TTree* ReadCSV(const TString& path, const char* name, const char* desc)
{
   std::ifstream in(path.Data());
   if (!in) return nullptr;
   std::string header;
   std::getline(in, header);              // 첫 줄(헤더) 건너뛰기
   TTree* t = new TTree(name, name);
   Long64_t n = t->ReadStream(in, desc, ',');
   printf("%-14s %10lld entries\n", name, n);
   return t;
}

void csv2root(const char* dir = "data/release1")
{
   TFile f(Form("%s/rip_detector.root", dir), "RECREATE");
   const char* sets[] = {"run1_physics", "run1_calib", "run2_physics", "run2_calib"};
   for (const char* s : sets) {
      TTree* t = ReadCSV(Form("%s/%s.csv", dir, s), s, "energy/D:time/D:psd/D");
      if (t) t->Write();
   }
   TTree* rl = ReadCSV(Form("%s/runlog.csv", dir), "runlog", "run/C:start_day/D:stop_day/D");
   if (rl) rl->Write();
   f.Close();
   printf("wrote %s/rip_detector.root\n", dir);
}
