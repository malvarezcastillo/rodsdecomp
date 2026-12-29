do
  local local1 = {}
  local local2, local3, local4
  Fadeout(true, true, 0, 60)
  WaitFade()
  OnGameFlag(4000)
  OnGameFlag(4001)
  DeleteAllEnemy()
  LoadMesData("s0068h.msg")
  HideParty(1, true)
  HideParty(2, true)

  local function GetMidpoint(unit1, unit2) -- lines 1021-1035
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function PlacePartyNearHero() -- lines 1041-1103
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

  local1.VISERUK = LoadUnit(3, 19)
  local1.BOOK = SearchUnitID(20, 75)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  local2, local3, local4 = GetUnitPos(local1.BOOK)
  SetUnitPos(0, local2 - 0.3, local3 - 0.2, local4 - 0.1)
  SetUnitPos(local1.VISERUK, local2 - 0.1, local3 - 0.2, local4 - 0.3)
  SetUnitDir(0, 1)
  SetUnitDir(local1.VISERUK, 1)
  local1.WAIT_TENGO = 0.4
  local1.WAIT_SHORT = 0.7
  local1.WAIT_NORMAL = 1
  local1.WAIT_LONG = 1.5
  local1.DEMOCAMERA_Z = 0.25
  local1.FLAME_CAMERA_TOPFAST = 20
  local1.FLAME_CAMERA_FAST = 30
  local1.FLAME_CAMERA_NORMAL = 45
  local1.FLAME_CAMERA_LATE = 60
  local1.EMOON_NORMAL = 96
  local1.EMOON_VISERUK = 96
  local1.camera = GetCameraDist()
  ChangeCameraDist(120, 1)
  EventCameraMode()
  local2, local3, local4 = GetUnitPos(local1.BOOK)
  SetCameraPos(local2 - 0.05, local3, local4 - 0.25 - 0.05)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(0, 0, local1.EMOON_BUYER, true)
  WaitTime(local1.WAIT_SHORT)
  EndEmotion(0)
  WaitTime(local1.WAIT_TENGO)
  SetMes(0)
  WaitTime(0.5)
  AddItem(22, 20, 1)
  UnloadUnit(local1.BOOK)
  PlaySe(4, 127)
  SetMes(6)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  local2, local3, local4 = GetUnitPos(local1.VISERUK)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(local1.WAIT_TENGO)
  SetMes(1)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(0, 2, local1.EMOON_BUYER)
  WaitTime(local1.WAIT_NORMAL)
  EndEmotion(0)
  WaitTime(local1.WAIT_TENGO)
  SetMes(2)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  SetUnitDir(local1.VISERUK, 0)
  local2, local3, local4 = GetMidpoint(0, local1.VISERUK)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(local1.WAIT_TENGO)
  SetUnitDir(0, 2)
  WaitTime(0.3)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(1432)
  UnloadMesData()
  UnloadUnit(local1.VISERUK)
  HideParty(1, false)
  HideParty(2, false)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
  OffGameFlag(4001)
end
