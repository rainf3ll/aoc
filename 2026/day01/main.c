#include <efi.h>
#include <efilib.h>

#define INPUT_FILE_PATH L"EFI\\BOOT\\input.txt"
#define EVIL_TRICK 1000 // i wont elaborate HAHAHAHAHA

EFI_STATUS Get_Input() {
  EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL *TextIn;

  EFI_GUID TextInExGuid = EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL_GUID;

  EFI_STATUS Status = uefi_call_wrapper(BS->LocateProtocol, 3, &TextInExGuid,
                                        NULL, (VOID **)&TextIn);

  if (EFI_ERROR(Status)) {
    return Status;
  }

  Print(L"Waiting for key\n");

  while (1) {
    EFI_KEY_DATA KeyData;
    EFI_STATUS KeyStatus =
        uefi_call_wrapper(TextIn->ReadKeyStrokeEx, 2, TextIn, &KeyData);

    if (KeyStatus == EFI_NOT_READY) {
      uefi_call_wrapper(BS->Stall, 1, 100000); // this hurts me
    } else {
      if (EFI_ERROR(KeyStatus)) {
        Print(L"OUCH\n");
        break;
      }

      break;
    }
  }

  return Status;
}

UINT16 Convert_To_Number(CHAR8 *Chars, UINT8 Digits) {
  UINT16 Result = 0;

  for (UINT8 i = 0; i < Digits; i++) {
    Result = Result * 10 + (Chars[i] - '0');
  }

  return Result;
}

// this function frees In_Data and allocates Out_Data.
// caller must free Out_Data.
EFI_STATUS Convert_Data(CHAR8 *In_Data, UINT16 **Out_Data, UINT64 In_DataSize,
                        UINT64 *Out_DataSize) {
  UINT8 CharDetected = 0;
  UINT64 OutSize = 0;

  // get the size of out data
  for (UINT64 i = 0; i < In_DataSize; i++) {
    if (In_Data[i] != '\n' && CharDetected != 1) {
      CharDetected = 1;
      OutSize++;
    }

    if (CharDetected == 1 && In_Data[i] == '\n') {
      CharDetected = 0;
    }
  }

  *Out_DataSize = OutSize;
  EFI_MEMORY_TYPE MemType = EfiLoaderData;
  EFI_STATUS Status = uefi_call_wrapper(BS->AllocatePool, 3, MemType,
                                        OutSize * sizeof(UINT16), Out_Data);

  if (EFI_ERROR(Status)) {
    Print(L"Convert Data Alloc Error\n");
  }

  CHAR8 Number[3];
  UINT8 Counter = 0;
  UINT64 WrittenToOut = 0;
  for (UINT64 i = 0; i < In_DataSize; i++) {
    if (In_Data[i] != '\n') {
      Number[Counter] = In_Data[i];
      Counter++;
    } else {
      (*Out_Data)[WrittenToOut] = Convert_To_Number(Number, Counter);
      Counter = 0;
      WrittenToOut++;
    }
  }

  uefi_call_wrapper(BS->FreePool, 1, In_Data);

  return EFI_SUCCESS;
}

// Caller must free buffer.
// In practice, Convert_Data frees it.
EFI_STATUS Get_Raw_Data(CHAR8 **Out_Data, UINT64 *Out_DataSize) {
  EFI_GUID SimpleFSProtocolGuid = EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID;
  EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *SimpleFSProtocol;

  EFI_FILE_PROTOCOL *Volume;

  EFI_STATUS Status = uefi_call_wrapper(
      BS->LocateProtocol, 3, &SimpleFSProtocolGuid, NULL, &SimpleFSProtocol);

  if (EFI_ERROR(Status)) {
    Print(L"FS Error\n");
    return Status;
  }

  Status = uefi_call_wrapper(SimpleFSProtocol->OpenVolume, 2, SimpleFSProtocol,
                             &Volume);

  if (EFI_ERROR(Status)) {
    Print(L"Volume Error\n");
    return Status;
  }

  EFI_FILE_PROTOCOL *File;
  UINT64 Mode = 1;
  UINT64 Attr = 0; // not relevant for this mode.

  Status = uefi_call_wrapper(Volume->Open, 5, Volume, &File, INPUT_FILE_PATH,
                             Mode, Attr);

  if (EFI_ERROR(Status)) {
    Print(L"File Open Error\n");
    uefi_call_wrapper(Volume->Close, 1, Volume);
    return Status;
  }

  EFI_FILE_INFO *Info = NULL;
  EFI_GUID InfoGuid = EFI_FILE_INFO_ID;
  UINTN Size = sizeof(EFI_FILE_INFO);

  Status = uefi_call_wrapper(File->GetInfo, 4, File, &InfoGuid, &Size,
                             NULL); // get size
  Status = uefi_call_wrapper(BS->AllocatePool, 3, EfiLoaderData, Size,
                             (VOID **)&Info);
  Status = uefi_call_wrapper(File->GetInfo, 4, File, &InfoGuid, &Size,
                             Info); // get info

  if (EFI_ERROR(Status)) {
    Print(L"GetInfo Error\n");
    uefi_call_wrapper(File->Close, 1, File);
    uefi_call_wrapper(Volume->Close, 1, Volume);
    return Status;
  }

  UINT64 FileSize = Info->FileSize;
  UINT64 BufSize = FileSize;
  CHAR8 *Buffer = NULL;

  EFI_MEMORY_TYPE MemType = EfiLoaderData;

  Status = uefi_call_wrapper(BS->AllocatePool, 3, MemType, FileSize, &Buffer);

  if (EFI_ERROR(Status)) {
    Print(L"AllocatePool Error\n");
    uefi_call_wrapper(File->Close, 1, File);
    uefi_call_wrapper(Volume->Close, 1, Volume);
    return Status;
  }

  // its reading time
  Status = uefi_call_wrapper(File->Read, 3, File, &BufSize, Buffer);

  if (EFI_ERROR(Status) || BufSize != FileSize) {
    Print(L"Read Error: %d Buf, %d FileSize\n", BufSize, FileSize);
  }

  uefi_call_wrapper(File->Close, 1, File);
  uefi_call_wrapper(Volume->Close, 1, Volume);

  *Out_DataSize = FileSize;
  *Out_Data = Buffer;
  return Status;
}

EFI_STATUS Silver(UINT16 *Data, UINT64 DataSize) {
  UINT64 Score = 1;

  // HAHAHAHAHAHAH
  UINT16 EvilTrick[EVIL_TRICK] = {0};

  for (UINT64 i = 0; i < DataSize; i++) {
    EvilTrick[Data[i]]++;
  }

  INT16 TopThree[3] = {-1};
  for (UINT8 i = 0; i < 3; i++) {
    INT16 HighestNotInsertedYet = 0;

    for (UINT16 j = 1; j < EVIL_TRICK; j++) {
      if (EvilTrick[j] > EvilTrick[HighestNotInsertedYet] && j != TopThree[0] &&
          j != TopThree[1] && j != TopThree[2]) {
        HighestNotInsertedYet = j;
      }
    }

    TopThree[i] = HighestNotInsertedYet;
    Score *= HighestNotInsertedYet;
    // Print(L"%ld\n", HighestNotInsertedYet);
  }

  Print(L"Silver: %ld\n", Score);
  return EFI_SUCCESS;
}

EFI_STATUS Gold(UINT16 *Data, UINT64 DataSize) {
  UINT64 Score = 1;

  // HAHAHAHAHAHAHAHAHAHAHAHAHAHAHA
  UINT16 EvilTrick[EVIL_TRICK] = {0};

  for (UINT64 i = 0; i < DataSize; i++) {
    EvilTrick[Data[i]]++;
  }

  INT16 TopThree[3] = {-1};
  for (UINT8 i = 0; i < 3; i++) {
    INT16 LowestNotInsertedYet = 0;

    // make sure we dont start with a nonexistent id
    // this needs to be a loop, we cant just EvilTrick[Data[0]], thats risky
    for (UINT16 j = 0; j < EVIL_TRICK; j++) {
      if (EvilTrick[j] > 0 && j != TopThree[0] && j != TopThree[1] &&
          j != TopThree[2]) {
        LowestNotInsertedYet = j;
        break;
      }
    }

    // literally repeat silver
    for (UINT16 j = 1; j < EVIL_TRICK; j++) {
      if (EvilTrick[j] > 0 && EvilTrick[j] < EvilTrick[LowestNotInsertedYet] &&
          j != TopThree[0] && j != TopThree[1] && j != TopThree[2]) {
        LowestNotInsertedYet = j;
      }
    }

    TopThree[i] = LowestNotInsertedYet;
    Score *= LowestNotInsertedYet;
    // Print(L"%ld\n", LowestNotInsertedYet);
  }

  Print(L"Gold: %ld\n", Score);
  return EFI_SUCCESS;
}

EFI_STATUS
EFIAPI
efi_main(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable) {
  InitializeLib(ImageHandle, SystemTable);

  Print(L"             ########             \n");
  Print(L"        #***************##        \n");
  Print(L"      ****+++++++++++******#      \n");
  Print(L"    ***++++++++++++++++******#    \n");
  Print(L"   **+++++++++++++++++++++*****   \n");
  Print(L"  **+++++++++++++++++++++++*****  \n");
  Print(L" **+++++++++++++++++++++++++***** \n");
  Print(L" *+++**++++++++++++++++++++++*****\n");
  Print(L" **++###+++++++++####+++++++++****\n");
  Print(L" **++###+++++++++####+++++++++****\n");
  Print(L" **++++++++++++++**++++++++++*****\n");
  Print(L" **++++++++++++++++++++++++++**** \n");
  Print(L"  **+++++*###*++++++++++++++****  \n");
  Print(L"   **++*########*+++++++++*****   \n");
  Print(L"    ****##########+++++++****#    \n");
  Print(L"      *****++**###++++******      \n");
  Print(L"        #****************#        \n");
  Print(L"             ********             \n");

  Print(L"I'm lost!\n");

  CHAR8 *Buf = NULL;
  UINT64 BufSize = 0;

  Print(L"Reading\n");
  EFI_STATUS Status = Get_Raw_Data(&Buf, &BufSize);

  if (EFI_ERROR(Status)) {
    uefi_call_wrapper(BS->FreePool, 1, Buf);
    goto PACK_IT_UP_DUDE;
  }

  UINT16 *Data = NULL;
  UINT64 DataSize = 0;
  Print(L"Conversion\n");
  Status = Convert_Data(Buf, &Data, BufSize, &DataSize);

  if (EFI_ERROR(Status)) {
    uefi_call_wrapper(BS->FreePool, 1, Buf);
    goto PACK_IT_UP_DUDE;
  }

  Print(L"Solving silver\n");
  Silver(Data, DataSize);

  Print(L"Solving gold\n");
  Gold(Data, DataSize);
  uefi_call_wrapper(BS->FreePool, 1, Data);

PACK_IT_UP_DUDE:
  Get_Input();
  return EFI_SUCCESS;
}
