Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4

  local function GetMidpoint(unit1, unit2) -- lines 1009-1023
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

  LoadMesData("s0008b.msg")
  OnGameFlag(4000)
  OnGameFlag(4001)
  OnGameFlag(4015)
  DispExtraCharacter(false)
  local1.LICIRU = LoadUnit(4, 19)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.ROUBA = LoadUnit(20, 42)
  SetUnitPos(local1.ROUBA, -13.4839, 0.0078, 14.1403)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("謎の老婆", "Mysterious Old Woman　", "Mysterious Old Woman　", local1.ROUBA)
  SetUnitDir(0, 0)
  SetUnitDir(local1.LICIRU, 0)
  SetUnitDir(local1.RUCIFY, 0)
  SetUnitDir(local1.ROUBA, 0)
  HideParty(1, true)
  HideParty(2, true)
  local2, local3, local4 = GetUnitPos(local1.ROUBA)
  SetUnitPos(0, local2 + 0.8, local3, local4 - 0.8)
  local2, local3, local4 = GetUnitPos(0)
  SetUnitPos(local1.LICIRU, local2 + 0.17, local3, local4 - 0.1)
  SetUnitPos(local1.RUCIFY, local2 + 0.3, local3, local4 + 0.1)
  local1.WAIT_TENGO = 0.4
  local1.WAIT_LONG = 1.5
  local1.WAIT_NORMAL = 1
  local1.WAIT_SHORT = 0.7
  local1.DEMOCAMERA_Z = 0.3
  local1.FLAME_CAMERA_TOPFAST = 20
  local1.FLAME_CAMERA_FAST = 30
  local1.FLAME_CAMERA_NORMAL = 45
  local1.FLAME_CAMERA_LATE = 60
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetUnitPos(local1.ROUBA)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  Fadein(true, false, eFADEIN_BRACK, 60)
  WaitFade()
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(local1.ROUBA, 10)
  WaitTime(local1.WAIT_LONG)
  EndEmotion(local1.ROUBA)
  WaitTime(local1.WAIT_TENGO)
  SetMes(0)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  local2, local3, local4 = GetUnitPos(0)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(local1.WAIT_TENGO)
  WaitTime(local1.WAIT_TENGO)
  SetEventMoveSpeedRate(0, 0.6)
  SetEventMoveSpeedRate(local1.LICIRU, 0.6)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.6)
  local2, local3, local4 = GetUnitPos(local1.ROUBA)
  MoveUnit(0, local2 + 0.3, local3, local4 - 0.3)
  MoveUnit(local1.LICIRU, local2 + 0.3 + 0.17, local3, local4 - 0.3 - 0.1)
  MoveUnit(local1.RUCIFY, local2 + 0.3 + 0.3, local3, local4 - 0.3 + 0.1)
  local2, local3, local4 = GetUnitPos(local1.ROUBA)
  local1.MCAMERA_X = (local2 + local2 + 0.15) / 2
  local1.MCAMERA_Y = (local3 + local3 + 0.15) / 2
  local1.MCAMERA_Z = (local4 + local4 - 0.15) / 2
  MoveCamera(local1.FLAME_CAMERA_LATE, local1.MCAMERA_X, local1.MCAMERA_Y, local1.MCAMERA_Z - local1.DEMOCAMERA_Z)
  WaitMoveUnit(0)
  WaitMoveUnit(local1.LICIRU)
  WaitMoveUnit(local1.RUCIFY)
  WaitMoveCamera()
  WaitTime(local1.WAIT_TENGO)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(0, 1, local1.EMOON_NORMAL)
  PlaySe(54)
  WaitTime(local1.WAIT_NORMAL)
  EndEmotion(0)
  WaitTime(local1.WAIT_TENGO)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  SetUnitDir(local1.ROUBA, 2)
  local2, local3, local4 = GetMidpoint(0, local1.ROUBA)
  MoveCamera(local1.FLAME_CAMERA_FAST, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(local1.WAIT_TENGO)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  Fadeout(true, false, 1, 60)
  WaitFade()
  Fadein(true, false, eFADEIN_WHITE, 60)
  WaitFade()
  SetMes(7)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(0.5)
  SetMes(21)
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(0.5)
  Fadeout(true, false, 1, 60)
  WaitFade()
  UnloadUnit(local1.ROUBA)
  WaitTime(WAIT_LONG) -- Original bug: WAIT_LONG is nil. It should be local1.WAIT_LONG
  Fadein(true, false, eFADEIN_WHITE, 60)
  WaitFade()
  WaitTime(WAIT_NORMAL) -- Original bug: WAIT_NORMAL is nil. It should be local1.WAIT_NORMAL
  SetMes(25)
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
  OnGameFlag(1906)
  SetMainQuestID(78)
  PlacePartyNearHero()
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
end
