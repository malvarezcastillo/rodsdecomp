Fadeout(true, true, 0, 60)
SetBgmVolume(0, 120)
WaitFade()
DeleteAllEnemy()
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 1005-1067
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

  local local3, local4, local5
  LoadMesData("s0057f.msg")
  DispExtraCharacter(false)
  local1.VISERUK = LoadUnit(3, 5)
  local1.LICIRU = LoadUnit(4, 19)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  SetUnitPos(0, 7.2178, 0.0078, -4.0654)
  local3, local4, local5 = GetUnitPos(0)
  SetUnitPos(local1.VISERUK, local3 + 0.2, local4, local5 - 0.2)
  SetUnitPos(local1.LICIRU, local3 - 0.2, local4, local5 - 0.3)
  local3, local4, local5 = GetUnitPos(0)
  SetUnitDir(0, 0)
  SetUnitDir(local1.VISERUK, 0)
  SetUnitDir(local1.LICIRU, 0)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.VISERUK, 2)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local3, local4, local5 = GetUnitPos(0)
  SetCameraPos(local3, local4, local5 - 0.3)
  WaitTime(0.5)
  OnGameFlag(4000)
  PlayBgm(4)
  SetFieldBgmNo(4)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 36, 1)
  PlaySe(55)
  WaitTime(0.5)
  SetUnitMotion(local1.LICIRU, 1)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  SetUnitMotion(local1.VISERUK, 1)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.25)
  SetUnitDir(0, 3)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 7, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  StartAutoEmotion(0, 5, 0.8)
  PlaySe(55)
  WaitTime(1.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ClearTalkInfo()
  DispExtraCharacter(true)
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.VISERUK)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  OnGameFlag(1329)
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
end
