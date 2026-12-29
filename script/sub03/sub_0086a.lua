local local1 = false
if GetChrType(1) ~= -1 and GetJob(1) == 13 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false or GetChrType(2) ~= -1 and GetJob(2) == 13 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 1) == false then
  local1 = true
end
if CheckGameFlag(1812) == true and CheckGameFlag(1814) == false then
  OffGameFlag(1811)
  OffGameFlag(1813)
  OffGameFlag(1815)
  OnGameFlag(1814)
end
if CheckGameFlag(1814) == true then
  if GetQuestID() ~= -1 and GetQuestID() ~= 86 then
    ChangeScript("/script/sub03/sub_0086d.lbn")
    return
  elseif CheckGameFlag(1813) == true and CheckGameFlag(1811) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0086b.lbn")
    return
  elseif CheckGameFlag(1810) == true and CheckGameFlag(1811) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0086b.lbn")
    return
  elseif CheckGameFlag(1811) == true and IsAllNoClassChangeCheck() == false then
    ChangeScript("/script/sub03/sub_0086d.lbn")
    return
  elseif CheckGameFlag(1815) == true then
    if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
      ChangeScript("/script/sub03/sub_0086j.lbn")
      return
    else
      ChangeScript("/script/sub03/sub_0086d.lbn")
      return
    end
  elseif CheckGameFlag(1810) == true and CheckGameFlag(1811) == true then
    ChangeScript("/script/sub03/sub_0086d.lbn")
    return
  elseif local1 == true then
    ChangeScript("/script/sub03/sub_0086i.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0086b.lbn")
    return
  end
elseif CheckGameFlag(1812) == true then
  ChangeScript("/script/sub03/sub_0086b.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 86 then
  ChangeScript("/script/sub03/sub_0086d.lbn")
  return
elseif CheckGameFlag(1813) == true and CheckGameFlag(1811) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0086f.lbn")
  return
elseif CheckGameFlag(1810) == true and CheckGameFlag(1811) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0086f.lbn")
  return
elseif CheckGameFlag(1811) == true and IsAllNoClassChangeCheck() == false then
  ChangeScript("/script/sub03/sub_0086d.lbn")
  return
elseif CheckGameFlag(1815) == true then
  if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
    ChangeScript("/script/sub03/sub_0086c.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0086d.lbn")
    return
  end
elseif CheckGameFlag(1810) == true and CheckGameFlag(1811) == true then
  ChangeScript("/script/sub03/sub_0086d.lbn")
  return
elseif GetGameProgress() >= 800 and local1 == true then
  ChangeScript("/script/sub03/sub_0086e.lbn")
  return
else
  ChangeScript("/script/sub03/sub_0086f.lbn")
  return
end
