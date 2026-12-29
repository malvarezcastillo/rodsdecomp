do
  local local1 = {}
  local local2, local3, local4, local5
  Fadeout(true, true, 0, 60)
  WaitFade()
  LoadMesData("s0052h.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1013-1027
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function PlacePartyNearHero() -- lines 1031-1093
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    end
    if local1.dir == 4 then
      local1.dir = 2
    end
    if local1.dir == 7 then
      local1.dir = 0
    end
    if local1.dir == 5 then
      local1.dir = 0
    end
    if local1.PT1 ~= -1 then
      local1.P1t = {
        0.2,
        -0.3,
        -0.2,
        -0.3,
        -0.2,
        0.3,
        0.2,
        0.3
      }
      SetUnitPos(1, local1.x + local1.P1t[local1.dir * 2 + 1], local1.y, local1.z + local1.P1t[local1.dir * 2 + 2])
      SetUnitDir(1, local1.dir)
    end
    if local1.PT2 ~= -1 then
      local1.P2t = {
        0.4,
        -0.15,
        -0.4,
        -0.15,
        -0.4,
        0.15,
        0.4,
        0.15
      }
      SetUnitPos(2, local1.x + local1.P2t[local1.dir * 2 + 1], local1.y, local1.z + local1.P2t[local1.dir * 2 + 2])
      SetUnitDir(2, local1.dir)
    end
  end

  DispExtraCharacter(false)
  HideParty(1, true)
  HideParty(2, true)
  local1.MAS = LoadUnit(21, 97)
  RegistTalkInfoL("ガーベラ ", "Gabera　", "Gabera　", local1.MAS)
  SetUnitPos(local1.MAS, -15.5264, 0.0078, 3.3003)
  SetUnitDir(local1.MAS, 1)
  local2, local3, local4 = GetUnitPos(local1.MAS)
  SetUnitPos(0, local2 + 0.5, local3, local4 + 0.2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  SetUnitDir(0, 3)
  local1.LICIRU = LoadUnit(4, 1)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  local2, local3, local4 = GetUnitPos(0)
  SetUnitPos(local1.LICIRU, local2 - 0.2, local3, local4 + 0.2)
  SetUnitDir(local1.LICIRU, 3)
  local1.DEMOCAMERA_Z = 0.3
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.camera = GetCameraDist()
  ChangeCameraDist(120)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.MAS)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  Fadein(true, false, 60)
  PlayBgm(13)
  WaitFade()
  DeleteAllEnemy()
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  PlaySe(41)
  StartAutoEmotion(local1.LICIRU, 0, 1)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(1)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 15, 2)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  StartAutoEmotion(0, 5, 1)
  PlaySe(55)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  PlaySe(42)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ChangeCameraDist(150, 1)
  WaitCameraDist()
  ClearTalkInfo("ガーベラ ")
  local1.DORA = LoadUnit(19, 72)
  RegistTalkInfoL("ガーベラ ", "Gabera　", "Gabera　", local1.DORA, 120, 800)
  SetUnitDir(local1.DORA, 1)
  local2, local3, local4 = GetUnitPos(local1.MAS)
  UnloadUnit(local1.MAS)
  SetUnitPos(local1.DORA, local2 - 0.1, local3, local4 + 0.25)
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(1)
  StartEmotion(0, 15)
  StartEmotion(local1.LICIRU, 15)
  SetMes(14)
  WaitTime(0.5)
  DPRINT("before a camera")
  SetMes(15)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  EndEmotion(0)
  EndEmotion(local1.LICIRU)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  StartAutoEmotion(0, 5, 1)
  PlaySe(55)
  WaitTime(1.5)
  SetMes(20)
  WaitTime(0.5)
  SetMes(21)
  WaitTime(0.5)
  PlaySe(42)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ChangeCameraDist(120, 1)
  WaitCameraDist()
  ClearTalkInfo()
  local1.BOSS = LoadUnit(19, 112)
  SetUnitScriptFile(local1.BOSS, "/script/sub02/sub_0052c.lbn")
  RegistTalkInfoL("ガーベラ ", "Gabera　", "Gabera　", local1.BOSS, 50)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  local2, local3, local4 = GetUnitPos(local1.DORA)
  UnloadUnit(local1.DORA)
  SetUnitPos(local1.BOSS, local2 + 0.1, local3, local4 - 0.4)
  SetUnitDir(local1.BOSS, 1)
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(1)
  SetMes(22)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(0.5)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  SetMes(25)
  SetBgmVolume(0, 120)
  WaitTime(0.5)
  SetMes(26)
  WaitTime(0.5)
  PlayBgm(27)
  SetFieldBgmNo(27)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.LICIRU)
  ClearTalkInfo()
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  Fadein(true, true, 30)
  WaitFade()
  OffGameFlag(4000)
end
