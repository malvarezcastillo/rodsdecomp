Fadeout(true, true, 0, 60)
SetBgmVolume(0, 90)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1009-1021
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  LoadMesData("s0008c.msg")

  local function PushBackUnit(unit, stepX, stepZ) -- lines 1031-1069
    local1.BACK_X = stepX
    local1.BACK_Z = stepZ
    local1.UNIT = unit
    local1.COUNT = 0
    local1.ax, local1.ay, local1.az = GetUnitPos(local1.UNIT)
    local1.cnt = 10
    while local1.cnt > 0 do
      local1.ax = local1.ax + local1.BACK_X
      local1.az = local1.az + local1.BACK_Z
      SetUnitPos(local1.UNIT, local1.ax, local1.ay, local1.az)
      WaitFrame(1)
      local1.cnt = local1.cnt - 1
    end
  end

  DispExtraCharacter(false)
  local1.LICIRU = LoadUnit(4, 19)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.x, local1.y, local1.z = 12.1697, 0.0078, -12.8379
  SetUnitPos(0, local1.x, local1.y, local1.z)
  SetUnitPos(local1.LICIRU, local1.x + 0.2, local1.y, local1.z - 0.3)
  SetUnitPos(local1.RUCIFY, local1.x + 0.3, local1.y, local1.z + 0.1)
  OnGameFlag(4000)
  OnGameFlag(4001)
  OnGameFlag(4015)
  DeleteAllEnemy()
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  SetUnitDir(0, 0)
  SetUnitDir(local1.LICIRU, 0)
  SetUnitDir(local1.RUCIFY, 0)
  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  MoveCameraBetween(0, local1.LICIRU, 1)
  WaitTime(0.5)
  Fadein(true, false, eFADEIN_BRACK, 60)
  PlayBgm(eBGM_ABANDONED_MINE)
  WaitFade()
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  WaitFrame(10)
  SetUnitDir(local1.RUCIFY, 3)
  WaitFrame(15)
  SetUnitDir(local1.LICIRU, 2)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  WaitFrame(20)
  SetUnitDir(local1.RUCIFY, 2)
  WaitFrame(10)
  SetUnitDir(local1.LICIRU, 1)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1)
  StartAutoEmotion(local1.LICIRU, 0, 1)
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  PlaySe(41)
  WaitTime(1)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  StartEmotion(local1.LICIRU, 22)
  SetMes(5)
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  SetMes(8)
  SetBgmVolume(0, 90)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.RUCIFY)
  ClearTalkInfo()
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  OffGameFlag(4000)
  OffGameFlag(4001)
  OffGameFlag(4015)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  OnGameFlag(1907)
  UnloadMesData()
  Fadein(true, true, 60)
  PlayBgm(5)
  WaitFade()
end
