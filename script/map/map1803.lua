local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 8.450000000000001
MapInfo.Camera.Z0 = -15
MapInfo.Camera.X1 = 18
MapInfo.Camera.Z1 = 1
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 8.4,
  Y0 = -2,
  Z0 = -13,
  X1 = 8.200000000000001,
  Y1 = 2,
  Z1 = -10,
  Action = 0,
  MapType = 18,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 7.5,
  Y0 = -2,
  Z0 = 1.1,
  X1 = 20,
  Y1 = 2,
  Z1 = 1.3,
  Action = 0,
  MapType = 18,
  MapNo = 7,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 8
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 1,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -3.8000000000000003,
  Y = 0.0078,
  Z = 10.4
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(107) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1803.lbn",
    X = 14.996582,
    Y = 0.0078,
    Z = -1.956543
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 12.3169,
  Y = 0.0078,
  Z = -11.05
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10.105,
  Y = 0.0078,
  Z = -9.0261
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 9.917,
  Y = 0.0078,
  Z = -5.5483
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 11.0676,
  Y = 0.0078,
  Z = -1.3301
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 15.2756,
  Y = 0.0078,
  Z = -2.7122
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 18}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 59}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 4
MapInfo.PopTime = 4
MapInfo.SurroundEffect = {
  {
    EfcID = 150,
    EfcPosX = 9.17,
    EfcPosY = 0.38,
    EfcPosZ = -12.05,
    EnableFlag = -1
  },
  {
    EfcID = 150,
    EfcPosX = 9.17,
    EfcPosY = 0.38,
    EfcPosZ = -10.84,
    EnableFlag = -1
  }
}
MapInfo.EfcNum = 2
SetFieldBgmNo(4)
